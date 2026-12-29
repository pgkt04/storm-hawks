"""Native HUD and input bindings for the offline client race scripts (Python 2.5)."""

from math import sqrt


class _Component(object):
    def __init__(self):
        self.text = ''
        self.labels = {}

    def write(self, label, message):
        self.labels[label] = message


class _RaceLayer(object):
    def __init__(self):
        self.reset()

    def reset(self):
        self.components = {'info': _Component(), 'race_bg': _Component()}

    def setText(self, component, label, message):
        self.components[component].write(label, message)


layer = _RaceLayer()


class _Summary(object):
    def __init__(self, position, crystals, boosts, gold, callback):
        if not callable(callback):
            raise TypeError('race summary requires a dismissal callback')
        self.text = '%s  |  %s gold' % (position, gold)
        self.crystals = int(crystals)
        self.boosts = int(boosts)
        self.callback = callback

    def click_accept(self):
        action = self.callback
        if action is None:
            return False
        self.callback = None
        action()
        return True


class Pickups(object):
    """Three crystal holders, as on the original race display, and feedback."""
    def __init__(self):
        self.slots = [False, False, False]
        self.crystals = self.boosts = 0

    def observe(self, race, prizes):
        """Fill a holder for each new crystal. Never changes a script's count."""
        text = ''
        while self.crystals < race.crystals:
            self.crystals += 1
            text = 'Blue crystal'
            if prizes:
                text += '  |  +10 gold at the finish'
            if False in self.slots:
                slot = self.slots.index(False)
                self.slots[slot] = True
                text += '  |  %d to boost' % (slot + 1)
        while self.boosts < race.boosts:
            self.boosts += 1
            text = 'Speed boost'
            if prizes:
                text += '  |  +5 gold at the finish'
        return text

    def mask(self):
        return sum([1 << slot for slot in range(3) if self.slots[slot]])


class _Session(object):
    def __init__(self, race):
        self.race = race
        self.player = None
        self.gates = []
        self.pickups = Pickups()
        self.pending_abandon = False
        self.summary = None
        self.paid = False

    def finished(self):
        return self.race.targetWaypoint < 0 and self.race.laps == self.race.lapsToFinish


_session = None
_course = None
_request = None
_feedback = ('', 0.0)
_last_player = None
_pots = {}
_next_handle = 0
_motion_epoch = 0


class _Pot(object):
    def __init__(self, matrix, radius, handler, player):
        self.matrix = matrix
        self.radius2 = radius * radius
        self.handler = handler
        self.space = player.spaceID
        self.stamp = _stamp(player)
        self.previous = self.relative(player.position)
        self.inside = False

    def relative(self, position):
        # Matrix providers can move between frames (e.g. an attached model
        # node). Do not freeze the translation at registration time.
        if hasattr(self.matrix, 'applyToOrigin'):
            cx, cy, cz = self.matrix.applyToOrigin()
        else:
            cx, cy, cz = self.matrix.translation
        x, y, z = position
        return (x - cx, y - cy, z - cz)


def _stamp(player):
    return (player.id, player.spaceID, getattr(player, 'teleportSerial', 0),
            _motion_epoch)


def reset_motion():
    """Invalidate sweeps across a discontinuous host reposition (e.g. Home)."""
    global _motion_epoch
    _motion_epoch += 1


def addPot(matrix, radius, handler):
    """Register a live spherical proximity trigger in the player's space."""
    import BigWorld
    global _next_handle
    radius = float(radius)
    if not radius > 0.0 or radius - radius != 0.0:
        raise ValueError('pot radius must be positive and finite')
    if not callable(handler):
        raise TypeError('pot handler must be callable')
    player = BigWorld.player()
    if player is None:
        raise RuntimeError('no current space for pot')
    pot = _Pot(matrix, radius, handler, player)
    _next_handle += 1
    _pots[_next_handle] = pot
    # Never call back synchronously: scripts have not saved the handle yet.
    return _next_handle


def delPot(handle):
    del _pots[handle]


def _edges(events, handle, previous, current, radius2, was_inside):
    # Intersect the segment of relative motion with the sphere, retaining the
    # crossing times so overlapping / successive triggers fire in travel order.
    x, y, z = previous
    ex, ey, ez = current
    start_inside = x*x + y*y + z*z <= radius2
    end_inside = ex*ex + ey*ey + ez*ez <= radius2
    if was_inside != start_inside:
        events.append((0.0, handle, 0 if start_inside else 1))
    if start_inside and end_inside:
        return
    dx, dy, dz = ex - x, ey - y, ez - z
    dd = dx*dx + dy*dy + dz*dz
    if dd == 0.0:
        return
    inv_dd = 1.0 / dd
    mid = -(x*dx + y*dy + z*dz) * inv_dd
    if not start_inside and not end_inside and not 0.0 <= mid <= 1.0:
        return
    mx, my, mz = x + mid*dx, y + mid*dy, z + mid*dz
    depth = radius2 - (mx*mx + my*my + mz*mz)
    if depth < 0.0 and not start_inside and not end_inside:
        return
    half = sqrt(max(0.0, depth) * inv_dd)
    if not start_inside:
        events.append((max(0.0, min(1.0, mid - half)), handle, 0))
    if not end_inside:
        events.append((max(0.0, min(1.0, mid + half)), handle, 1))


def _pump_pots(pots, player, current_player):
    if not pots:
        return
    if player is None:
        for pot in pots.values():
            pot.stamp = None
            pot.inside = False
        return
    stamp = _stamp(player)
    events = []
    position = player.position
    for handle in pots:
        pot = pots[handle]
        if pot.space != player.spaceID:
            pot.stamp = None
            pot.inside = False
            continue
        q = pot.relative(position)
        previous = pot.previous if stamp == pot.stamp else q
        _edges(events, handle, previous, q, pot.radius2, pot.inside)
        pot.previous = q
        pot.stamp = stamp
    events.sort()
    for fraction, handle, edge in events:
        pot = pots.get(handle)
        entered = edge == 0
        if pot is None or entered == pot.inside:
            continue
        pot.inside = entered
        pot.handler(entered, handle)
        # Callbacks may remove later triggers, install new ones or move the
        # player to a different space. Never deliver an obsolete crossing.
        if current_player() is not player or _stamp(player) != stamp:
            break


def _is_pickup(entity):
    return entity.__class__.__name__ in ('Race_Crystal', 'Race_Boost')


def _retire():
    global _session
    session = _session
    if session is None or not getattr(session.race, 'cleanedUp', False):
        return
    # restorePlayerAndExit marks itself cleanedUp even if the profile reload
    # failed. That is not a successful transition to a new hub avatar.
    import BigWorld
    restored = BigWorld.player()
    if restored is None or restored is session.player:
        raise RuntimeError('RaceInfo completed cleanup without restoring the player')
    # A space unload can already have called leaveWorld. Otherwise release
    # the triggers installed by the two original pickup enterWorld methods.
    space = session.race.race_space
    for entity in BigWorld.entities.values():
        if entity.spaceID == space and _is_pickup(entity) and hasattr(entity, 'pot'):
            entity.leaveWorld()
    for handle in [h for h in _pots if _pots[h].space == space]:
        del _pots[handle]
    _session = None
    layer.reset()


def _bind(hub, racer):
    global _session
    race = hub.user.race
    if (racer is None or racer is hub or racer.id != race.race_avatar_id
            or racer.spaceID != race.race_space or not hasattr(race, 'racers')):
        raise RuntimeError('RaceInfo did not prepare the local racer')
    # enterWorld built a new User for this entity. Route its pickup and avatar
    # events to the same race whose callbacks are already scheduled.
    racer.user.race = race
    # add_gold runs on the race player, not on the hub player. Carry the
    # actual local account balance, not a new entity's default balance.
    racer.gold = race.world_snapshot['gold']
    racer.inventory = race.world_snapshot['inventory']
    session = _Session(race)
    session.player = racer
    session.gates = [(v.x, v.y, v.z) for v in race.waypoints]
    layer.reset()
    _session = session


def course():
    """The custom course session (see track.py), if the pilot is on one."""
    return _course


def install(session):
    global _course
    _course = session


def busy():
    return _session is not None or _request is not None


def finish_transform():
    """Run the pending second half of Avatar.transform without its delay."""
    import compat
    callbacks = compat.state.callbacks
    for ref, item in callbacks.items():
        if getattr(item[1], '__name__', '') == 'finishTransform':
            del callbacks[ref]
            item[1]()
            return


def _console(player):
    import BigWorld
    for entity in BigWorld.entities.values():
        if entity.__class__.__name__ == 'Console' and entity.spaceID == player.spaceID:
            if (entity.position - player.position).length() <= BigWorld.target.maxDistance:
                return entity
    return None


def request(track_id, console=False):
    """Queue a stock trial for the next tick: a map must not change mid-frame."""
    global _request
    import BigWorld
    player = BigWorld.player()
    if player is None:
        return 'Enter the world first.'
    if _course is not None:
        return 'Leave the map kit first.'
    if busy():
        return 'A race is already under way.'
    if player.transforming or player.ph_name == 'Dummy':
        return 'The pilot is not ready yet.'
    if console and _console(player) is None:
        return 'Move closer to the lists console.'
    _request = (track_id, console)
    return ''


def notify(text):
    global _feedback
    import BigWorld
    _feedback = (text, BigWorld.time() + 2.2)


def notice():
    """Short-lived pickup feedback for the display."""
    import BigWorld
    text, until = _feedback
    if BigWorld.time() < until:
        return text
    return ''


def use_crystal(slot):
    """The original crystalhandler: spend a held crystal for a boost."""
    import BigWorld
    player = BigWorld.player()
    if _course is not None:
        pickups = _course.pickup_log
    elif _session is not None:
        pickups = _session.pickups
    else:
        return 'Crystals can be used during a race.'
    if controls_locked() or player.transforming or player.ph_name not in ('Bike', 'Plane'):
        return 'The skyride is not ready to boost.'
    if not pickups.slots[slot]:
        return 'Crystal holder %d is empty.' % (slot + 1)
    pickups.slots[slot] = False
    player.boost()
    return ''


def recover():
    """Handle Home on a custom map. False leaves the original town teleport."""
    if _course is None:
        return False
    _course.recover()
    return True


def hides(entity):
    """Townsfolk stand in the original town, not on an authored map."""
    return _course is not None and not _course.shows(entity)


def begin(track_id, console=False):
    """Start a track through the hub User, not a second copy of its RaceInfo."""
    import BigWorld
    if type(track_id) is not int or track_id not in (0, 1):
        raise ValueError('unknown solo track: %r' % (track_id,))
    _retire()
    hub = BigWorld.player()
    if _session is not None or _course is not None or hub is None or hub.transforming:
        return False
    from Bitcasters.Const import isOnline
    if isOnline():
        raise RuntimeError('solo race bridge requires an offline player')
    if console:
        _console(hub).is_challenged_by(hub.user, track_id)
    else:
        hub.user.beginSoloRace(track_id)
    _bind(hub, BigWorld.player())
    return True


def on_enter(entity):
    """Dispatch pickup lifecycle after the host installs the entity properties.

    The caller handles other entity classes. Pickup scripts register their own
    moving-node/entity pots, animation callbacks and replenishment timers.
    """
    if not _is_pickup(entity):
        return False
    if not hasattr(entity, 'pot'):
        entity.enterWorld()
    return True


def controls_locked():
    # doneRace invalidates the target two seconds BEFORE showResultsScreen
    # dismounts the racer. No new transform may span that vehicle change.
    if _course is not None:
        return _course.locked()
    return _session is not None and (_session.pending_abandon or _session.race.targetWaypoint < 0)


def reward_policy(add_gold):
    """Keep the script's calculation, but accept a race credit only once, after the final gate."""
    def credit(player, amount):
        # A course anybody can author must never be a source of gold.
        if _course is not None:
            return player.gold
        session = _session
        if session is not None:
            if player is not session.player or session.summary is None:
                raise ValueError('race credit outside settlement')
            # The original offline scoring code proposes placement gold even
            # after doneRace(False). Never write that proposal to the pilot.
            if not session.finished() or session.paid:
                return player.gold
            session.paid = True
        return add_gold(player, amount)
    return credit


def abandon():
    """One forfeit request, including during the loading/countdown transition."""
    if _course is not None:
        return _course.abandon()
    session = _session
    if session is None or session.pending_abandon:
        return False
    race = session.race
    if getattr(race, 'targetWaypoint', -1) < 0:
        return False
    # The first countdown tick binds the GUI layer. Cancelling earlier would
    # leave a queued race start or suppress the script's GAVE UP notification.
    if race.startTimeValid and race.msgCount >= 0:
        race.abandon()
    else:
        session.pending_abandon = True
    return True


def dialog(kind, **kw):
    """Factory entry point called by the real showResultsScreen."""
    if kind != 'summary':
        raise ValueError('not a race dialog: %s' % kind)
    session = _session
    if session is None or session.summary is not None:
        raise RuntimeError('unexpected race summary')
    session.summary = _Summary(**kw)
    if not session.finished():
        session.summary.text = 'No gold awarded'
    return session.summary


def accept():
    if _course is not None:
        return _course.accept()
    session = _session
    if session is None or session.summary is None:
        return False
    return session.summary.click_accept()


def tick(dt):
    """Dispatch spatial events after movement; never advance RaceInfo by time."""
    import BigWorld
    global _last_player, _request
    if _course is not None:
        _course.tick()
        if _course.live():
            _pump_pots(_pots, _course.player, BigWorld.player)
            text = _course.pickup_log.observe(_course, False)
            if text:
                notify(text)
        return
    _retire()
    if _request is not None:
        track_id, console = _request
        _request = None
        if (console and _console(BigWorld.player()) is None) or not begin(track_id, console):
            notify('The race could not start. Try again.')
    player = BigWorld.player()
    # A script-initiated solo race from the console or world context menu uses
    # User.beginSoloRace directly. Observe that same player hand-off as well.
    if player is not _last_player:
        previous = _last_player
        _last_player = player
        if _session is None and player is not None and previous is not None:
            race = getattr(getattr(previous, 'user', None), 'race', None)
            if (getattr(race, 'world_player_ref', None) is previous
                    and getattr(race, 'race_avatar_id', None) == player.id
                    and race.race_space == player.spaceID):
                _bind(previous, player)
    session = _session
    if session is not None and session.pending_abandon and session.race.startTimeValid and session.race.msgCount >= 0:
        session.pending_abandon = False
        session.race.abandon()
    if not controls_locked():
        _pump_pots(_pots, player, BigWorld.player)
        if session is not None:
            text = session.pickups.observe(session.race, True)
            if text:
                notify(text)


def info():
    """Snapshot GUI values; no simulation, trap delivery or save writes here."""
    if _course is not None:
        return _course.info()
    session = _session
    if session is None or getattr(session.race, 'cleanedUp', False):
        return dict(target=-1, laps=0, totalLaps=0, elapsed=0.0, gates=[],
                    gateRadii=[], message='', result='', boosts=0, crystals=0,
                    held=0, custom=0, trackId=-1, raceFinished=0, raceClock=0.0)
    race = session.race
    labels = layer.components['race_bg'].labels
    # The script's live timer and final_time have different origins. Preserve
    # both instead of running a second stopwatch or calculating rewards here.
    if hasattr(race, 'final_time'):
        elapsed = race.final_time
        # final_time starts 1.5 s after Go!; the recording clock starts at Go!
        clock = race.final_time + 1.5
        crystals = race.final_crystals
        boosts = race.final_boosts
    else:
        elapsed = float(labels.get('timer', 0.0))
        clock = -3.0
        if race.startTimeValid:
            import BigWorld
            clock += BigWorld.time() - race.startTime
        crystals = race.crystals
        boosts = race.boosts
    result = ''
    if session.summary is not None:
        result = session.summary.text
        crystals = session.summary.crystals
        boosts = session.summary.boosts
    total = race.lapsToFinish
    lap = min(max(1, race.laps + 1), total)
    return dict(target=race.targetWaypoint, laps=lap, totalLaps=total,
                elapsed=elapsed, gates=session.gates, gateRadii=[],
                held=session.pickups.mask(), custom=0, trackId=race._TRACK,
                raceFinished=int(session.finished()), raceClock=clock,
                message=layer.components['info'].text, result=result,
                boosts=boosts, crystals=crystals)
