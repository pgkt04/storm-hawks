"""Authored trials on the pilot's current map (Python 2.5).

The original RaceInfo owns the two shipped tracks and their prizes. A custom
course reuses only the original pickup entities, trigger volumes and bike
start; it has its own gate order and result and never touches gold or saves.
"""

import sys
import racing

IDLE, PARKED, RIDING, COUNTDOWN, RACING, FINISHED, RESULTS = range(7)
MAX_LAPS, MAX_GATES, MAX_PICKUPS = 20, 64, 256
# Beyond these the world recovery and flight ceiling take the pilot back.
EDGE, FLOOR, CEILING = 985.0, -90.0, 280.0
COUNT = 1.5
MESSAGES = ('Ready', 'Set', 'Go!', '')
RESULT_DELAY = 2.0
# Script entity and property for each map document pickup kind.
KINDS = (('Race_Crystal', 'itemType', 0), ('Race_Crystal', 'itemType', 1),
         ('Race_Boost', 'boostType', 0), ('Race_Boost', 'boostType', 1),
         ('Race_Boost', 'boostType', 2))


class _Point(object):
    def __init__(self, position):
        self.translation = position


class Plan(object):
    """One validated course, as sent by the native map kit."""
    def __init__(self, name, laps, circuit, plane, spawn, gates, pickups):
        self.name = name
        self.laps = int(laps)
        self.circuit = circuit == '1'
        self.plane = plane == '1'
        self.spawn, self.yaw = _point(spawn.split(','))
        self.gates = [_point(row.split(',')) for row in _rows(gates)]
        self.pickups = []
        for row in _rows(pickups):
            fields = row.split(',')
            kind = int(fields[0])
            if not 0 <= kind < len(KINDS):
                raise ValueError('unknown pickup')
            self.pickups.append((kind,) + _point(fields[1:]))
        if not 1 <= self.laps <= MAX_LAPS:
            raise ValueError('laps must be 1 to %d' % MAX_LAPS)
        if len(self.gates) > MAX_GATES or len(self.pickups) > MAX_PICKUPS:
            raise ValueError('too many gates or pickups')
        for position, radius in self.gates:
            if not 2.0 <= radius <= 200.0:
                raise ValueError('gate radius must be 2 to 200 m')

        # A lap needs somewhere else to go before returning to gate 1.
        self.timed = len(self.gates) > int(self.circuit)
        if not self.circuit:
            self.laps = 1


def _rows(text):
    return [row for row in text.split(';') if row]


def _point(fields):
    x, y, z, extra = [float(field) for field in fields]
    if not (abs(x) < EDGE and FLOOR < y < CEILING and abs(z) < EDGE):
        raise ValueError('spawn, gates and pickups must be inside the playable area')
    if not abs(extra) < 1000.0:
        raise ValueError('invalid course value')
    return (x, y, z), extra


class Course(object):
    """The pilot's stay in the map kit, from first park until stop."""
    def __init__(self, player):
        import BigWorld
        user = player.user
        self.player = player
        self.world = BigWorld
        self.home = (tuple(player.position), player.yaw, player.ph_name, user.instabike)
        self.stock_race = user.race
        user.race = self
        self.plan = None
        self.phase = PARKED
        self.pickups = []
        self.gates = []
        self.clear()

    def clear(self):
        self.crystals = self.boosts = 0
        self.pickup_log = racing.Pickups()
        self.target = -1
        self.laps = -1
        self.elapsed = 0.0
        self.message = self.result = ''
        self.complete = False
        self.last = None

    # The pickup scripts report to user.race exactly as on a shipped track.
    def collect_crystal(self):
        if self.live():
            self.crystals += 1

    def collect_boost(self):
        if self.live():
            self.boosts += 1

    def live(self):
        return self.phase in (RIDING, RACING)

    def locked(self):
        return self.phase in (PARKED, FINISHED, RESULTS)

    def shows(self, entity):
        return self.phase != PARKED and (entity is self.player or entity.id in self.pickups)

    def _physics(self, name):
        __import__('Physics').attach(self.player, name)

    def _place(self, position, yaw):
        self.player.user.teleport(position, (yaw, 0.0, 0.0))

    def _mount(self, plane):
        """Mount through the script's own start sequence, then fly if asked."""
        player = self.player
        player.user.setVehicle(1, 'Dummy')
        player.user.instabike = 1
        player.unlock()
        if plane:
            self._physics('Plane')
            player.flying = True

    def _dismount(self):
        user = self.player.user
        user.setVehicle(0, 'Biped')
        user.instabike = 0

    def _settle(self):
        # Avatar.transform finishes from a callback that assumes the vehicle
        # is unchanged. Complete it before this course replaces the vehicle.
        if self.player.transforming:
            racing.finish_transform()

    def _clean(self):
        """Remove live triggers and the pickups with their pending animations."""
        for handle in self.gates:
            racing.delPot(handle)
        self.gates = []
        for ref in self.pickups:
            entity = self.world.entities.get(ref)
            if entity is None:
                continue
            for action in list(entity.model.active.values()):
                action.stop()
            entity.leaveWorld()
            del self.world.entities[ref]
        self.pickups = []

    def park(self):
        self._settle()
        self._clean()
        self.phase = PARKED
        self.message = self.result = ''
        self.target = -1
        self._dismount()
        # Holds the pilot in place whatever the edited scene does below them.
        self._physics('Dummy')

    def start(self, plan):
        self._settle()
        self._clean()
        self.clear()
        self.plan = plan
        self._dismount()
        self._place(plan.spawn, plan.yaw)
        for kind, position, yaw in plan.pickups:
            script, field, value = KINDS[kind]
            self.pickups.append(self.world.createEntity(
                script, self.player.spaceID, 0, position, (yaw, 0.0, 0.0), {field: value}))
        if plan.timed:
            self.phase = COUNTDOWN
            self.target = 0
            self.player.user.setVehicle(1, 'Dummy')
            self.began = self.world.time()
            self.message = MESSAGES[0]
        else:
            self.phase = RIDING
            if plan.plane:
                self._mount(True)
        racing.reset_motion()

    def _go(self):
        self._mount(self.plan.plane)
        self.phase = RACING
        self.began += 2 * COUNT
        for position, radius in self.plan.gates:
            self.gates.append(racing.addPot(_Point(position), radius, self._crossed))

    def _crossed(self, entered, handle):
        if not entered or self.phase != RACING or handle != self.gates[self.target]:
            return
        passed = self.target
        self.last = passed
        self.target = (passed + 1) % len(self.gates)
        if not self.plan.circuit:
            if self.target == 0:
                self._end(True)
        elif passed == 0:
            self.laps += 1
            if self.laps == self.plan.laps:
                self._end(True)

    def _end(self, complete):
        self.elapsed = max(0.0, self.world.time() - self.began)
        self.complete = complete
        self.phase = FINISHED
        self.target = -1
        self.message = ('GAVE UP', 'FINISH!')[complete]
        self.ended = self.world.time()
        if complete:
            __import__('Sound').PlayEffect('music/fanfare')

    def abandon(self):
        if self.phase == COUNTDOWN:
            self.elapsed = 0.0
            self.began = self.world.time()
        elif self.phase != RACING:
            return False
        self._end(False)
        return True

    def tick(self):
        now = self.world.time()
        if self.phase == COUNTDOWN:
            step = int((now - self.began) / COUNT)
            if step >= 2:
                self._go()
            self.message = MESSAGES[min(step, 2)]
        if self.phase == RACING:
            self.elapsed = now - self.began
            if self.message and self.elapsed >= COUNT:
                self.message = ''
        elif self.phase == FINISHED and now - self.ended >= RESULT_DELAY:
            self._dismount()
            self._clean()
            self.phase = RESULTS
            outcome = ('Course not completed', 'Course complete')[self.complete]
            self.result = outcome + '  |  no gold'

    def accept(self):
        if self.phase != RESULTS:
            return False
        self.park()
        return True

    def recover(self):
        """Return to the last gate passed (or the spawn), with the clock running."""
        if self.phase not in (RIDING, RACING) or self.player.transforming:
            return
        position, yaw = self.plan.spawn, self.plan.yaw
        if self.last is not None:
            position = self.plan.gates[self.last][0]
            yaw = self.player.yaw
        self._place(position, yaw)
        racing.reset_motion()

    def stop(self):
        self._settle()
        self._clean()
        position, yaw, physics, instabike = self.home
        self._dismount()
        self._place(position, yaw)
        if physics in ('Bike', 'Plane'):
            self._mount(physics == 'Plane')
            self.player.user.instabike = instabike
        self.player.user.race = self.stock_race
        racing.reset_motion()

    def info(self):
        running = self.phase in (COUNTDOWN, RACING, FINISHED, RESULTS)
        gates = running and self.plan.gates or []
        total = running and self.plan.laps or 0
        return dict(target=self.target, laps=min(max(1, self.laps + 1), total),
                    totalLaps=total, elapsed=self.elapsed,
                    gates=[position for position, radius in gates],
                    gateRadii=[radius for position, radius in gates],
                    message=self.message, result=self.result,
                    boosts=self.boosts, crystals=self.crystals,
                    held=self.pickup_log.mask(), custom=self.phase,
                    trackId=-1, raceFinished=0, raceClock=0.0)


def _enter():
    """The current stay, or a new one. Returns (course, player-facing error)."""
    import BigWorld
    player = BigWorld.player()
    course = racing.course()
    if course is not None:
        return course, ''
    if player is None:
        return None, 'Enter the world first.'
    if racing.busy():
        return None, 'Finish the current race first.'
    if player.transforming:
        return None, 'Wait for the skyride to finish transforming.'
    if player.ph_name == 'Dummy':
        return None, 'The pilot is not ready yet.'
    course = Course(player)
    racing.install(course)
    return course, ''


def query(parts):
    course = racing.course()
    if course is None:
        return [[str(IDLE), '0', '0', '0', '0']]
    return [[str(course.phase), str(int(course.complete)), '%.3f' % course.elapsed,
             str(course.crystals), str(course.boosts)]]


def command(parts):
    verb, args = parts[0], parts[1:]
    if verb == 'start' and args in (['0'], ['1']):
        return racing.request(int(args[0]))
    if verb == 'console' and args in (['race_1'], ['race_2']):
        return racing.request(int(args[0] == 'race_2'), True)
    if verb == 'crystal' and args in (['0'], ['1'], ['2']):
        return racing.use_crystal(int(args[0]))
    if verb == 'custom' and len(args) == 7:
        try:
            plan = Plan(*args)
        except ValueError:
            return 'This course cannot be played: %s.' % sys.exc_info()[1]
        course, error = _enter()
        if not error:
            course.start(plan)
        return error
    if verb == 'retry' and not args:
        course = racing.course()
        if course is None or course.plan is None:
            return 'There is no course to restart.'
        course.start(course.plan)
        return ''
    if verb == 'park' and not args:
        course, error = _enter()
        if not error:
            course.park()
        return error
    if verb == 'stop' and not args:
        course = racing.course()
        if course is not None:
            racing.install(None)
            course.stop()
        return ''
    raise ValueError('unknown track command')
