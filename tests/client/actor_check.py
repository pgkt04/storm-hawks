"""Call run(actors) in the embedded host after installing Math and BigWorld."""
import math
import BigWorld


class _Clock(object):
    """Private script clock, so no test callback reaches the live world."""
    def __init__(self):
        self.now = 100.0
        self.queue = []

    def time(self):
        return self.now

    def callback(self, delay, function):
        self.queue.append((self.now + delay, len(self.queue), function))

    def advance(self, dt):
        self.now += dt
        due = sorted(item[:2] for item in self.queue if item[0] <= self.now)
        for when, index in due:
            function = [i for i in self.queue if i[1] == index][0][2]
            self.queue = [(i[1] == index and (1e9,) or i[:1]) + i[1:] for i in self.queue]
            function()


class _Motion(object):
    grounded = True
    vertical = 0.0


class _User(object):
    """The parts of User.startGesture and abortGesture that touch the actor."""
    def __init__(self, player):
        self.player = player

    def startGesture(self, name):
        self.player.queued = self.player.cm.gesture(name)
        self.player.queued()
        self.player.cell.startGesture(name)

    def abortGesture(self):
        self.player.queued.stop()
        self.player.queued = None
        self.player.cell.abortGesture()


def run(actors):
    saved = BigWorld.time, BigWorld.callback
    clock = _Clock()
    BigWorld.time, BigWorld.callback = clock.time, clock.callback
    try:
        _controls(actors)
        _clips(actors, clock)
    finally:
        BigWorld.time, BigWorld.callback = saved


def _close(state, clip, phase):
    assert state[0] == clip and abs(state[1] - phase) < 1e-4, (state, clip, phase)


def _clips(actors, clock):
    vec = actors.Vector3
    player = actors.Entity()
    player.physics = 0
    player.ph_name = 'Biped'
    player.filter = actors.PlayerAvatarFilter()
    player.cm = actors.HumanCharacter(player, 0, {}, 1)
    player.motion = _Motion()
    player.user = _User(player)
    actors.tick(player, 0.1)
    actors.tick(player, 1.0)
    _close(actors.animation(player), 'idle001', 0.33)

    # A quarter turn is one authored cycle, across the +-pi seam as well.
    player.yaw = 3.0
    player.physics.teleport((0, 0, 0), (3.0, 0, 0))
    actors.tick(player, 0.1)
    player.yaw = 3.0 + math.pi/8 - 2*math.pi
    actors.tick(player, 0.1)
    _close(actors.animation(player), 'turnright001', 0.25)
    player.yaw -= math.pi/8
    actors.tick(player, 0.1)
    _close(actors.animation(player), 'turnleft001', 0.25)
    actors.tick(player, 0.1)
    assert actors.animation(player)[0] == 'idle001'

    # Emotes hold their timing and block a second action; fidgets yield.
    assert actors.gesture(player, 'throw001')
    assert actors.gesture(player, 'wave001') == ''
    clock.advance(49/60.0)
    actors.tick(player, 0.1)
    _close(actors.animation(player), 'wave001', 0.5)
    assert actors.gesture(player, 'bowing001') and actors.jump(player)
    clock.advance(1.0)
    assert actors.animation(player)[0] == 'idle001'
    player.user.startGesture('idleaction001')
    actors.tick(player, 0.1)
    assert actors.animation(player)[0] == 'idleaction001'
    player.physics.velocity = (0, 0, 1)
    actors.tick(player, 0.1)
    assert player.queued is None and actors.animation(player)[0] == 'idle001'
    player.physics.velocity = (0, 0, 0)

    # One leap: rise, fall, touch down and recover. Small drops keep the gait.
    motion = player.motion
    assert actors.jump(player) == ''
    motion.grounded = False
    motion.vertical = 4.25
    actors.tick(player, 0.02)
    _close(actors.animation(player), 'jump001A', 8/12.0)
    assert actors.jump(player) and actors.gesture(player, 'wave001')
    motion.vertical = -8.5
    actors.tick(player, 0.02)
    _close(actors.animation(player), 'jump001B', 7/23.0)
    motion.grounded = True
    motion.vertical = 0.0
    actors.tick(player, 0.02)
    actors.tick(player, 0.1)
    _close(actors.animation(player), 'jump001B', 10/23.0)
    actors.tick(player, 1.0)
    assert actors.animation(player)[0] == 'idle001'
    motion.grounded = False
    motion.vertical = -3.0
    actors.tick(player, 0.02)
    assert actors.animation(player)[0] == 'idle001'
    motion.vertical = -7.5
    actors.tick(player, 0.02)
    assert actors.animation(player)[0] == 'jump001B'
    player.physics.teleport((0, 0, 0), (0, 0, 0))
    motion.grounded = True
    actors.tick(player, 0.02)
    assert actors.animation(player)[0] == 'idle001'

    # Steering cannot cut a transformation short, but shows once it is done.
    player.cm.setVehicle(actors.Skyride())
    player.ph_name = 'Bike'
    assert actors.gesture(player, 'wave001') and actors.jump(player) == ''
    _close(actors.animation(player), 'bike', 0)
    player.model.action('left')()
    _close(actors.animation(player), 'left', 0)
    player.model.action('bike_to_fly')()
    clock.advance(0.25)
    player.model.action('right')()
    _close(actors.animation(player), 'bike_to_fly', 0.5)
    player.ph_name = 'Plane'
    clock.advance(0.3)
    _close(actors.animation(player), 'fly', 0)
    player.model.action('rightplane')()
    _close(actors.animation(player), 'rightplane', 0)
    player.cm.setVehicle(None)
    player.ph_name = 'Biped'
    assert actors.animation(player)[0] == 'idle001'

    # The rotor track does not hide the hit, nor the crystal its own spin.
    pickup = actors.Entity()
    pickup.position = vec(10, 20, 30)
    pickup.itemType = 1
    pickup.model = actors.Model('environments/shared/tracks/power ups/crystalholder_air.model')
    pickup.crystalModel = actors.Model('environments/shared/props/Crystals/bluecrystal.model')
    pickup.model.action('blades')()
    pickup.model.action('hit')()
    burst = actors.Model('vfx/vfx-crystalpickup.model')
    pickup.model.node('HP_crystal').attach(burst)
    assert actors.effects(pickup) == []
    burst.action('crystalpickup')()
    clock.advance(16/30.0)
    _close(actors.animation(pickup), 'hit', 16/59.0)
    (name, where, clip, phase), = actors.effects(pickup)
    assert name == 'fx_crystal' and abs(where[1] - 20.156953) < 0.0001
    _close((clip, phase), 'crystalpickup', 0.5)

    seen = set()
    menu = actors.Preview()
    for step in range(3000):
        clock.advance(0.1)
        clip, phase = menu.sample(step % 2)
        assert 0 <= phase <= 1
        seen.add(clip)
    assert seen == set(actors.GESTURES + ('idle001',))


def _controls(actors):
    vec = actors.Vector3
    player = actors.Entity()
    player.physics = 0
    player.ph_name = 'Biped'
    player.filter = actors.PlayerAvatarFilter()
    player.cm = actors.HumanCharacter(player, 0, {}, 1)
    feet = []
    for side, odd in (('L', 1), ('R', 0)):
        trigger = actors.FootTrigger(odd)
        trigger.footstepCallback = lambda velocity, foot: feet.append(foot)
        player.model.node('HP_foot_' + side).attach(trigger)

    # A blocked control must not play a contact or advance the gait. Motion
    # crossing two authored footfalls in one host tick must deliver both.
    player.physics.velocity = (0, 0, 9)
    actors.tick(player, 0.5)
    assert not feet and actors.animation(player)[0] == 'idle001'
    player.position = vec(0, 0, 4.5)
    actors.tick(player, 0.5)
    assert feet == [1, 0] and actors.key(player) == 'avatar'
    _close(actors.animation(player), 'sprint001', 0.125)
    player.physics.teleport((5, 2, 8), (math.pi/2, 0, 0))
    actors.tick(player, 0.02)
    assert feet == [1, 0] and actors.animation(player)[0] == 'idle001'
    serial = player.teleportSerial

    # Seek success must follow the collision-resolved position. A request
    # interrupted by teleport must never turn into a successful arrival.
    outcomes = []
    player.physics.velocity = (0, 0, 3)
    player.physics.seek((8, 2, 8, math.pi/2), 10, 10, outcomes.append)
    actors.tick(player, 0.1)
    assert not outcomes and player.physics.velocity.z > 2.99
    player.physics.teleport((8, 2, 8), (math.pi/2, 0, 0))
    actors.tick(player, 0.1)
    assert outcomes == [False] and player.teleportSerial > serial
    player.physics.velocity = (0, 0, 3)
    player.physics.seek((9, 2, 8, math.pi/2), 10, 10, outcomes.append)
    player.position = vec(9, 2, 8)
    actors.tick(player, 0.1)
    assert outcomes == [False, True] and player.physics.velocity.z == 0

    player.cm.armour = {'shirt': {'breast': 'copper'}}
    pin = player.model.node('HP_breast')
    assert abs(pin.position.x - 8.96) < 0.0001
    assert abs(pin.position.y - 3.3708) < 0.0001
    player.cm.armour = {}
    assert not pin.attachments
    player.cm.setVehicle(actors.Skyride())
    player.ph_name = 'Bike'
    assert actors.key(player) == 'bike'
    effect = actors.create('vfx/particles/skimmer_trails.xml')
    nozzle = player.model.node('HP_thrustjet_L')
    nozzle.attach(effect)
    assert effect.active and abs(effect.position.x - 7.57406) < 0.0001
    player.ph_name = 'Plane'
    assert actors.key(player) == 'plane'
    player.cm.setVehicle(None)
    player.ph_name = 'Biped'
    player.model.node('HP_thrustjet_L').detach(effect)
    assert not effect.active and not nozzle.attachments

    # The pot keeps its provider, not a world-space snapshot or model origin.
    pickup = actors.Entity()
    pickup.model = actors.Model('environments/shared/tracks/power ups/airbooster.model')
    pot = pickup.model.node('HP_trigger')
    pickup.position = vec(10, 20, 30)
    pickup.yaw = math.pi/2
    assert abs(pot.applyToOrigin().z - 29.570146) < 0.0001
    assert abs(pot.translation.y - 23.362759) < 0.0001
    pickup.model = actors.Model('environments/shared/tracks/power ups/crystalholder_air.model')
    pickup.itemType = 1
    pickup.crystalModel = actors.Model('environments/shared/props/Crystals/bluecrystal.model')
    assert actors.key(pickup) == 'crystal_air'
    pickup.crystalModel.visible = False
    assert actors.key(pickup) == 'crystal_holder'
