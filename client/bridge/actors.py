"""Local actor bindings for the original client scripts (Python 2.5)."""
import math
import BigWorld
from Math import Vector3


def _vec(value):
    if isinstance(value, Vector3):
        return value
    return Vector3(*value)


class Transform(object):
    """A live provider. Pots and cameras outlive the frame that created them."""
    def __init__(self, source):
        self.source = source

    position = property(lambda self: self.source.position)
    translation = property(lambda self: self.position)
    yaw = property(lambda self: self.source.yaw)
    pitch = property(lambda self: self.source.pitch)
    roll = property(lambda self: self.source.roll)

    def applyToOrigin(self):
        return self.position

    def applyVector(self, vector):
        # Roll about the nose, pitch up, then yaw from +Z towards +X.
        x, y, z = vector
        s, c = math.sin(self.roll), math.cos(self.roll)
        x, y = x*c - y*s, x*s + y*c
        s, c = math.sin(self.pitch), math.cos(self.pitch)
        y, z = y*c + z*s, z*c - y*s
        s, c = math.sin(self.yaw), math.cos(self.yaw)
        return Vector3(x*c + z*s, y, z*c - x*s)

    def applyPoint(self, point):
        return self.position + self.applyVector(point)


class DumbFilter(object):
    """Sample motion after collision, not the requested control velocity."""
    def __init__(self):
        self.last = None
        self.velocity = Vector3(0, 0, 0)

    def reset(self, position):
        self.last = tuple(position)
        self.velocity = Vector3(0, 0, 0)

    def sample(self, position, dt):
        if self.last is None or dt <= 0:
            self.reset(position)
        else:
            x, y, z = position
            a, b, c = self.last
            self.velocity = Vector3((x-a)/dt, (y-b)/dt, (z-c)/dt)
            self.last = x, y, z
        return self.velocity


class AvatarFilter(DumbFilter):
    # Half-life of the observed velocity, in seconds; never smooth the body.
    halfLife = 0.06

    def sample(self, position, dt):
        previous = self.velocity
        raw = DumbFilter.sample(self, position, dt)
        if self.halfLife and dt > 0:
            k = 0.5 ** (dt / self.halfLife)
            self.velocity = previous * k + raw * (1.0-k)
        return self.velocity


class PlayerAvatarFilter(AvatarFilter):
    halfLife = 0.0


class AvatarDropFilter(DumbFilter):
    def sample(self, position, dt):
        v = DumbFilter.sample(self, position, dt)
        self.velocity = Vector3(0, v.y, 0)
        return self.velocity


class Body(object):
    """Control surface written by Physics.attach and the selected controller.

    velocity is local to the pilot. Only the native mover can change position
    during a seek; its *observed* result determines arrival or timeout.
    """
    def __init__(self, owner, kind):
        if kind not in (-1, 0, 1):
            raise ValueError('unknown physics type: %r' % kind)
        self.owner = owner
        self.type = kind
        self.collide = self.fall = kind != -1
        self.thrust = self.turn = self.brake = 0.0
        self._velocity = Vector3(0, 0, 0)
        self._seek = None

    def _setVelocity(self, value):
        x, y, z = value
        old = self._velocity
        if x != old.x or y != old.y or z != old.z:
            self._velocity = Vector3(x, y, z)

    velocity = property(lambda self: self._velocity, _setVelocity)

    def _finish(self, success):
        request = self._seek
        self._seek = None
        self.velocity = (0, 0, 0)
        self.thrust = self.turn = self.brake = 0.0
        if request is not None:
            request[-1](success)

    def stop(self):
        self._finish(False)

    def teleport(self, position, direction):
        # A caller can retain this vector as a waypoint or recovery position.
        target = Vector3(*position)
        yaw, pitch, roll = direction
        self.stop()
        owner = self.owner
        owner.position = target
        owner.yaw, owner.pitch, owner.roll = yaw, pitch, roll
        owner.teleportSerial += 1
        owner.filter.reset(target)

    def teleportSpace(self, spaceID):
        self.stop()
        self.owner.spaceID = spaceID
        self.owner.teleportSerial += 1
        self.owner.filter.reset(self.owner.position)

    def seek(self, destination, timeout, yawSpeed, callback):
        x, y, z, yaw = destination
        v = self.velocity
        speed = math.hypot(v.x, v.z)
        if self._seek is not None:
            self.stop()
        self._seek = (x, y, z, yaw, speed, BigWorld.time() + timeout,
                      yawSpeed, callback)
        self._steer(0.0)

    def _steer(self, dt):
        x, y, z, yaw, speed, deadline, rate, callback = self._seek
        owner = self.owner
        p = owner.position
        dx, dz = x-p.x, z-p.z
        distance = math.hypot(dx, dz)
        atTarget = distance < 0.025
        heading = yaw if atTarget else math.atan2(dx, dz)
        angle = heading - owner.yaw
        angle = math.atan2(math.sin(angle), math.cos(angle))
        turn = max(-rate*dt, min(rate*dt, angle))
        owner.yaw += turn
        if atTarget and abs(y-p.y) < 0.1 and abs(angle-turn) < 0.001:
            self._finish(True)
        elif BigWorld.time() >= deadline:
            self._finish(False)
        elif atTarget:
            self.velocity = (0, 0, 0)
        else:
            if dt > 0:
                speed = min(speed, distance/dt)
            self.velocity = (speed*math.sin(angle-turn), 0,
                             speed*math.cos(angle-turn))


class _LocalCell(object):
    """Only local presentation changes; no mailboxes or remote operations."""
    def __init__(self, owner):
        self.owner = owner
        self._gesture = None

    def transform(self):
        self.owner.flying = self.owner.ph_name == 'Bike'

    def alight(self):
        self.owner.mountType = 0
        self.owner.flying = False

    def startGesture(self, name):
        queued = self.owner.queued
        if queued.name != name:
            raise ValueError('gesture differs from the queued action')
        self._gesture = queued.action

    def _gestureName(self):
        if self._gesture is not None and self._gesture.started is not None:
            return self._gesture.name
        return None

    gesture = property(_gestureName)

    def abortGesture(self):
        if self.gesture is not None:
            self._gesture.stop()
        self._gesture = None


class Entity(object):
    def __init__(self):
        self.position = Vector3(0, 0, 0)
        self.teleportSerial = 0
        self.yaw = self.pitch = self.roll = 0.0
        self.matrix = Transform(self)
        self._model = self._physics = None
        self._filter = DumbFilter()
        self.cell = _LocalCell(self)
        self.mountType = 0
        self.flying = False
        self.mountBegan = None
        self.fxMakerPS = {}
        self._leap = None
        self._facing = None

    def _setPosition(self, value):
        self._position = _vec(value)

    def _setModel(self, model):
        if self._model is not None:
            self._model._parent = None
        self._model = model
        if model is not None:
            model._parent = self.matrix

    def _setPhysics(self, kind):
        if self._physics is not None:
            self._physics.stop()
        self._physics = None if kind is None else Body(self, kind)

    def _setFilter(self, value):
        value.reset(self.position)
        self._filter = value

    position = property(lambda self: self._position, _setPosition)
    inWorld = property(lambda self: BigWorld.entities.get(self.id) is self)
    model = property(lambda self: self._model, _setModel)
    physics = property(lambda self: self._physics, _setPhysics)
    filter = property(lambda self: self._filter, _setFilter)


class Servo(object):
    def __init__(self, matrix):
        self.matrix = matrix

    def position(self):
        return self.matrix.translation


class FootTrigger(object):
    def __init__(self, odd, sound=None):
        self.odd = odd
        self.sound = sound
        self.footstepCallback = None

    def contact(self, velocity):
        if self.footstepCallback is not None:
            self.footstepCallback(velocity, self.odd)
        if self.sound:
            BigWorld.sound(self.sound).play()


# Metres of CTRL_MASTER travel in one cycle, or radians for the turn steps,
# then the phase at which each foot hardpoint comes back down to rest height.
_GAITS = {
    'walk001': (1.4076, ((0.2, 'HP_foot_L'), (0.7, 'HP_foot_R'))),
    'sidestepleft001': (2.4, ((.25, 'HP_foot_L'), (.75, 'HP_foot_R'))),
    'sidestepright001': (2.4, ((.25, 'HP_foot_R'), (.75, 'HP_foot_L'))),
    'sprint001': (4.0, ((0.25, 'HP_foot_L'), (0.65, 'HP_foot_R'))),
    'walkback001': (1.4, ((0.29, 'HP_foot_L'), (0.79, 'HP_foot_R'))),
    'turnleft001': (math.pi/2, ((0.4, 'HP_foot_L'), (0.925, 'HP_foot_R'))),
    'turnright001': (math.pi/2, ((0.5, 'HP_foot_R'), (0.95, 'HP_foot_L')))}
# Upper trigger speed of sprint001. Turbo travel does not spin the legs faster.
_SPRINT_LIMIT = 50.0
_TURN_RATE = 0.25


class Motor(object):
    """Movement matching and authored foot contacts on a single model."""
    def __init__(self):
        self.matchCaps = []
        self.lastMatch = None
        self.boredNotifier = None
        self.patience = self.fuse = 0.0
        self.phase = 0.0
        self.entityCollision = self.collisionRooted = False

    def contact(self, model, foot, velocity):
        node = model.nodes.get(foot)
        if node:
            for item in node.attachments:
                if isinstance(item, FootTrigger):
                    item.contact(velocity)

    def sample(self, model, velocity, turn, dt):
        speed = math.hypot(velocity.x, velocity.z)
        if 0 in self.matchCaps:
            match = 'onbike_idle001'
        elif speed < 0.01:
            match = 'idle001'
            if abs(turn) > _TURN_RATE*dt:
                match = ('turnleft001', 'turnright001')[turn > 0]
        elif abs(velocity.x*math.cos(model.yaw)-velocity.z*math.sin(model.yaw)) > .8*speed:
            side = velocity.x*math.cos(model.yaw)-velocity.z*math.sin(model.yaw)
            match = 'sidestepleft001' if side < 0 else 'sidestepright001'
        elif velocity.x*math.sin(model.yaw) + velocity.z*math.cos(model.yaw) < 0:
            match = 'walkback001'
        elif speed < 3.5:
            match = 'walk001'
        else:
            match = 'sprint001'
        if match != self.lastMatch:
            self.fuse = self.phase = 0.0
            self.lastMatch = match
        if match == 'idle001':
            if self.boredNotifier and self.patience > 0 and not model.active:
                self.fuse += dt
                if self.fuse >= self.patience:
                    self.fuse = 0.0
                    self.boredNotifier(match)
        if match not in _GAITS:
            self.phase = (self.phase + dt*30.0/_FRAMES[model.asset][match]) % 1.0
            return
        stride, contacts = _GAITS[match]
        if match == 'walkback001' and model.asset == 'char_human_m_body':
            stride = 1.365
        travel = abs(turn) if match.startswith('turn') else dt*min(speed, _SPRINT_LIMIT)
        start = self.phase
        end = start + travel/stride
        for cycle in range(int(end) + 1):
            for phase, foot in contacts:
                if start < cycle + phase <= end:
                    self.contact(model, foot, velocity)
        self.phase = end % 1.0


class Leap(object):
    """Fit the two authored halves of the jump to the physical arc.

    jump001A leaves the ground on frame 4 of 12. jump001B touches down on
    frame 7 of 23 and spends the rest recovering. Physics owns the height.
    """
    LAUNCH = 8.5

    def __init__(self):
        self.clip = 'jump001A'
        self.phase = 4/12.0
        self.landed = False

    def fly(self, vertical):
        amount = min(1.0, abs(vertical)/self.LAUNCH)
        if vertical > 0:
            self.clip = 'jump001A'
            self.phase = (12 - 8*amount)/12.0
        else:
            self.clip = 'jump001B'
            self.phase = 7*amount/23.0

    def land(self, dt):
        """Advance the recovery. False once the pilot is standing again."""
        if not self.landed:
            self.landed = True
            self.clip = 'jump001B'
            self.phase = 7/23.0
        else:
            self.phase += dt*30.0/23.0
        return self.phase < 1.0


class _Emitter(object):
    def __init__(self, path):
        self.path = path
        self.node = self.started = None

    def _attach(self, node):
        self.node = node
        self.started = None if node is None else BigWorld.time()

    active = property(lambda self: self.node is not None)
    position = property(lambda self: self.node.position if self.node else None)


def create(path):
    return _Emitter(path)


# Model-space hardpoints composed down the corresponding .visual hierarchies.
_ANCHORS = {
    'airbooster': {'HP_trigger': (0.429854, 3.362759, 0.0),
                   'HP_vfx': (0.0, 0.0, 0.0)},
    'crystalholder_air': {'HP_crystal': (0.022108, 0.156953, -0.013884)},
    'vfx-crystalpickup': {'HP_attach': (0.0, 0.0, 0.0)},
    'lists': {'HP_trigger': (0.0, 0.50899, -1.02858)},
    'char_human_m_body': {
        'HP_base': (0.0, 0.0108, 0.0), 'HP_head': (0.0, 1.8508, 0.04),
        'HP_breast': (0.0, 1.3708, -0.04), 'HP_stomach': (0.0, 1.1908, 0.04),
        'HP_leg_L': (-0.08, 1.0708, 0.04), 'HP_leg_R': (0.08, 1.0708, 0.04),
        'HP_knee_L': (-0.08, 0.6708, 0.04), 'HP_knee_R': (0.08, 0.6708, 0.04),
        'HP_shin_L': (-0.08, 0.6708, 0.04), 'HP_shin_R': (0.08, 0.6708, 0.04),
        'HP_foot_L': (-0.08, 0.0108, 0.04), 'HP_foot_R': (0.08, 0.0108, 0.04),
        'HP_upperarm_L': (-0.22, 1.5708, -0.06), 'HP_upperarm_R': (0.22, 1.5708, -0.06),
        'HP_forearm_L': (-0.22, 1.3108, -0.04), 'HP_forearm_R': (0.22, 1.3108, -0.04),
        'HP_wrist_L': (-0.22, 1.0508, 0.0), 'HP_wrist_R': (0.22, 1.0508, 0.0),
        'HP_hand_L': (-0.22, 0.9708, 0.02), 'HP_hand_R': (0.22, 0.9708, 0.02)},
    'char_human_f_body': {
        'HP_base': (0.0, 0.0, 0.0), 'HP_head': (0.0, 1.88, 0.02),
        'HP_breast': (0.0, 0.0, 0.0), 'HP_stomach': (0.0, 1e-6, 0.0),
        'HP_leg_L': (0.0, 1e-6, 0.0), 'HP_leg_R': (-1e-6, 0.0, 0.0),
        'HP_shin_L': (0.0, 1e-6, 0.0), 'HP_shin_R': (-1e-6, 0.0, 0.0),
        'HP_foot_L': (0.0, 1e-6, 0.0), 'HP_foot_R': (-1e-6, 0.0, 0.0),
        'HP_upperarm_L': (-1e-6, -1e-6, 0.0), 'HP_upperarm_R': (0.0, 0.0, 0.0),
        'HP_forearm_L': (-1e-6, -1e-6, 0.0), 'HP_forearm_R': (0.0, 0.0, 0.0),
        'HP_wrist_L': (-1e-6, -1e-6, 0.0), 'HP_wrist_R': (-0.000096, 9e-6, -1e-5),
        'HP_hand_L': (-1e-6, -1e-6, -1e-6), 'HP_hand_R': (-0.000096, 8e-6, -1e-5)},
    'skim_as3-standard_rig': {
        'HP_base': (0.0, 0.0, 0.0),
        'HP_dirt': (0.0, 0.0, -1.72854),
        'HP_pipejet_L': (-0.24108, 1.49269, -1.13738),
        'HP_pipejet_R': (0.24903, 1.49269, -1.13738),
        'HP_thrustjet_L': (-0.58054, 1.40061, -1.42594),
        'HP_thrustjet_R': (0.58849, 1.40061, -1.42594)}}


class ModelNode(Transform):
    def __init__(self, model, name):
        Transform.__init__(self, model)
        self.name = name
        self.attachments = []

    def _position(self):
        model = self.source
        if self.name == 'Scene Root':
            return model.position
        offset = _ANCHORS[model.asset][self.name]
        return model.position + model.matrix.applyVector(offset)

    position = property(_position)

    def attach(self, item):
        if item in self.attachments:
            raise ValueError('attachment already present')
        if isinstance(item, Model):
            item._parent = self
        elif isinstance(item, _Emitter):
            item._attach(self)
        elif not isinstance(item, FootTrigger):
            raise TypeError('unsupported node attachment')
        self.attachments.append(item)

    def detach(self, item):
        # Timed effects may expire after a user has switched vehicles.
        if isinstance(item, _Emitter) and item.node is not self:
            return item.node.detach(item)
        self.attachments.remove(item)
        if isinstance(item, Model):
            item._parent = None
        elif isinstance(item, _Emitter):
            item._attach(None)


# End minus first frame at the authored 30 Hz. A zero span is a held pose.
# Timing data is read from the model/ANCA pairs, not a gameplay cooldown.
_HUMAN = {'idle001': 100, 'idleaction001': 927, 'walk001': 30,
          'sprint001': 20, 'turnleft001': 40, 'turnright001': 40,
          'fistpump001': 50, 'defeat001': 179}
_FRAMES = {
    'char_human_m_body': dict(_HUMAN, onbike_idle001=100, walkback001=39,
        bowing001=89, wave001=49, run001=20, idleheavybreath001=47,
        jump001A=12, jump001B=23,
        sidestepleft001=40, sidestepright001=40, throw001=50,
        getonbike001=100, getonbike002=100, getonbike003=100),
    'char_human_f_body': dict(_HUMAN, onbike_idle001=23, walkback001=40,
        sidestepleft001=40, sidestepright001=40, bowing001=90, wave001=48),
    'char_wallop_m_body': {'anim_wallop_m_idleaction001': 927},
    'skim_as3-standard_rig': {'bike_to_fly': 15, 'fly_to_bike': 15,
        'bike': 0, 'left': 0, 'right': 0, 'fly': 0, 'leftplane': 0,
        'rightplane': 0},
    'vfx-skim-pipejet001': {'mediumspeed': 4},
    'vfx-skim-thrustjet001': {'mediumspeed': 4},
    'vfx-crystalpickup': {'crystalpickup': 32},
    'bluecrystal': {'crystal_rotate': 30},
    'crystalholder_air': {'blades': 30, 'idle': 119, 'hit': 59},
    'airbooster': {'idle': 29}, 'vfx-airbooster': {'vfx': 29},
    'vfx-groundboost002': {'vfx': 30},
    'vfx-groundboost-posts': {'groundboostposts': 30},
    'lists': {'cycle_flippers': 269}}
_LOOP = ('idle001', 'onbike_idle001', 'anim_wallop_m_idleaction001',
         'mediumspeed', 'crystal_rotate', 'blades', 'idle', 'cycle_flippers')


_BIKE_POSES = ('bike', 'left', 'right')
_PLANE_POSES = ('fly', 'leftplane', 'rightplane')


class Action(object):
    def __init__(self, model, name):
        self.model = model
        self.name = name
        self.duration = _FRAMES[model.asset][name] / 30.0
        self.blendOutTime = 0.0
        if self.name in _BIKE_POSES:
            self.blendOutTime = 0.5
        elif self.name in _PLANE_POSES:
            self.blendOutTime = 0.7
        elif name == 'hit':
            self.blendOutTime = 0.3
        self.track = int(model.asset == 'crystalholder_air' and name != 'blades')
        self.started = None
        self._generation = 0

    def __call__(self, after=0.0, callback=None):
        self._generation += 1
        token = self._generation
        def start():
            if token != self._generation:
                return
            if self.duration == 0:
                # Filler poses sit underneath a running transformation. Steering
                # must not cut the fold short.
                self.model.pose = self.name
                return
            current = self.model.active.get(self.track)
            if current is not None and current is not self:
                current.stop()
            self.started = BigWorld.time()
            self.model.active[self.track] = self
            if callback is not None or self.name not in _LOOP:
                BigWorld.callback(self.duration, finish)
        def finish():
            if token != self._generation:
                return
            if self.name not in _LOOP:
                self.stop()
            if callback is not None:
                callback()
        if after > 0:
            BigWorld.callback(after, start)
        else:
            start()

    def stop(self):
        self._generation += 1
        if self.model.active.get(self.track) is self:
            del self.model.active[self.track]
        self.started = None

    def phase(self):
        elapsed = (BigWorld.time() - self.started) / self.duration
        return elapsed % 1.0 if self.name in _LOOP else min(1.0, elapsed)


class Model(object):
    # Visibility-box heights of the models used for script target labels.
    _heights = {'lists': 3.06332, 'char_human_m_body': 2.53772,
                'char_human_f_body': 2.23537, 'char_wallop_m_body': 2.25689}

    def __init__(self, *paths):
        self.paths = paths
        self.asset = paths[0].rsplit('/', 1)[-1].rsplit('.', 1)[0].lower()
        self._parent = None
        self._position = Vector3(0, 0, 0)
        self.nodes = {}
        self.active = {}
        self.pose = None
        self.visible = True
        self.motors = [Motor()]
        self.height = self._heights.get(self.asset)

    def _positionOfModel(self):
        for motor in self.motors:
            if isinstance(motor, Servo):
                return motor.position()
        return self._parent.translation if self._parent else self._position

    position = property(_positionOfModel)
    yaw = property(lambda self: self._parent.yaw if self._parent else 0.0)
    pitch = property(lambda self: self._parent.pitch if self._parent else 0.0)
    roll = property(lambda self: self._parent.roll if self._parent else 0.0)
    matrix = property(lambda self: self._parent or Transform(self))

    def node(self, name):
        if name not in self.nodes:
            self.nodes[name] = ModelNode(self, name)
        return self.nodes[name]

    def addMotor(self, motor):
        self.motors.append(motor)

    def delMotor(self, motor):
        self.motors.remove(motor)

    def action(self, name):
        return Action(self, name)

    def getSound(self, key):
        return BigWorld.sound(key)


class Skyride(object):
    def __init__(self):
        self.model = Model('vehicles/Air Skimmer III Standard/models/skim_as3-standard_rig.model')
        self._jets = []

    def mount(self, body):
        self.model.node('HP_base').attach(body)
        for part in ('pipejet', 'thrustjet'):
            for side in ('L', 'R'):
                node = self.model.node('HP_%s_%s' % (part, side))
                jet = Model('vehicles/vfx/vfx-skim-%s001.model' % part)
                node.attach(jet)
                jet.action('mediumspeed')()
                self._jets.append((node, jet))
        body.action('onbike_idle001')()

    def unmount(self, body):
        self.model.node('HP_base').detach(body)
        for node, jet in self._jets:
            node.detach(jet)
        self._jets = []
        action = body.active.get(0)
        if action is not None:
            action.stop()


class _Gesture(object):
    def __init__(self, body, name):
        self.name = name
        self.action = body.action(name)

    def __call__(self):
        self.action()

    def stop(self):
        self.action.stop()


class HumanCharacter(object):
    """Presentation state for the prebuilt character parts in the scene."""
    def __init__(self, entity, hair, dyes, gender=1, clothes=0):
        self._entity = entity
        self._vehicle = None
        self.gender = gender
        self.hair = hair
        self.clothes = clothes
        self.highlight = False
        self._armour = {}
        self._pieces = []
        for channel in ('eyeColour', 'skinColour', 'hairColour1', 'hairColour2',
                        'clothesColour1', 'clothesColour2'):
            setattr(self, channel, dyes.get(channel, 128))
        sex = ('female', 'male')[gender]
        self._path = 'characters/human/%s/models/%%s/char_human_%s_%%s.model' % (sex, sex[0])
        self._body = Model(self._path % ('body', 'body'), self._path % ('body', 'head'))
        entity.model = self._body
        if hair:
            self._body.node('HP_head').attach(Model(self._path % ('hair', 'hair%03d' % hair)))

    def _setArmour(self, value):
        for node, part in self._pieces:
            node.detach(part)
        self._pieces = []
        for slot, locations in value.items():
            for name, tint in locations.items():
                # The female rig ships only this subset of trim resources.
                if not self.gender and name not in ('breast', 'forearm_L', 'forearm_R',
                        'leg_R', 'shin_L', 'shin_R', 'upperarm_L', 'upperarm_R'):
                    continue
                part = Model(self._path % ('armour', 'armr001_' + name))
                setattr(part, slot, tint)
                node = self._body.node('HP_' + name)
                node.attach(part)
                self._pieces.append((node, part))
        self._armour = value

    armour = property(lambda self: self._armour, _setArmour)

    def setVehicle(self, vehicle):
        previous = self._vehicle
        self._entity.mountBegan = None
        if previous is not None:
            previous.unmount(self._body)
        self._vehicle = vehicle
        owner = self._entity
        if vehicle is None:
            owner.model = self._body
            owner.cell.alight()
        else:
            owner.model = vehicle.model
            vehicle.mount(self._body)
            owner.mountType = 1
        return previous

    def gesture(self, name):
        return _Gesture(self._body, name)

    def emoting(self):
        action = self._body.active.get(0)
        return action is not None and action.name not in _LOOP


# A jump-free drop shows the fall only at a speed that no walkable slope causes.
_FALL_SPEED = -7.0


def _airborne(entity, velocity, dt):
    """Track one leap or fall; True while it replaces the ground gait."""
    motion = getattr(entity, 'motion', None)
    leap = entity._leap
    if motion is None or entity.mountType:
        entity._leap = None
    elif not motion.grounded:
        if leap is None and motion.vertical < _FALL_SPEED:
            leap = entity._leap = Leap()
        if leap is not None:
            leap.fly(motion.vertical)
    elif leap is not None:
        if not leap.landed:
            body = entity.cm._body
            body.motors[0].contact(body, 'HP_foot_R', velocity)
        if not leap.land(dt) or math.hypot(velocity.x, velocity.z) >= 0.01:
            entity._leap = None
    return entity._leap is not None


def tick(entity, dt):
    motion = entity.filter.sample(entity.position, dt)
    body = entity.physics
    if body is not None and body._seek is not None:
        body._steer(dt)
    character = getattr(entity, 'cm', None)
    if character is None:
        return
    serial, yaw = entity._facing or (None, 0.0)
    entity._facing = entity.teleportSerial, entity.yaw
    turn = 0.0
    if serial != entity.teleportSerial:
        entity._leap = None
    elif not _emote(entity):
        turn = entity.yaw - yaw
        turn = math.atan2(math.sin(turn), math.cos(turn))
    model = character._body
    airborne = _airborne(entity, motion, dt)
    for motor in model.motors:
        if isinstance(motor, Motor):
            if airborne:
                motor.fuse = 0.0
            else:
                motor.sample(model, motion, turn, dt)
    # WorldMode.update cancels only the bored fidget on input, never an emote.
    action = model.active.get(0)
    if action is not None and action.name == 'idleaction001':
        if (airborne or model.motors[0].lastMatch != 'idle001'
                or body is not None and (body.velocity.x or body.velocity.z)):
            entity.user.abortGesture()


def _emote(player):
    action = player.cm._body.active.get(0)
    return action is not None and action.name in GESTURES


# WorldMode.click_gestures: wave, bow, fistpump, defeat.
GESTURES = ('wave001', 'bowing001', 'fistpump001', 'defeat001')


def gesture(player, name):
    """Run a player emote through User. Return '' or a message for the player."""
    if name not in GESTURES:
        return 'Unknown action.'
    if player is None:
        return 'No active pilot.'
    if player.ph_name != 'Biped':
        return 'Get off the skimmer first.'
    if not player.motion.grounded:
        return 'Wait until you land.'
    if _emote(player):
        return 'Finish the current action first.'
    player._leap = None
    player.user.startGesture(name)
    return ''


def jump(player):
    """Start the jump clip. The host applies the impulse only when this is ''."""
    if not player.motion.grounded:
        return 'Wait until you land.'
    if player.mountType:
        return ''  # the skimmer has no authored hop
    if _emote(player):
        return 'Finish the current action first.'
    player._leap = Leap()
    return ''


class Preview(object):
    """CharCreationScene.animate for the menu pilot, as a repeatable sequence.

    The script draws at 10 Hz with a 2% chance of one of the four emotes.
    """
    def __init__(self):
        self.seed = 1
        self.name = None
        self._rest()

    def _random(self):
        self.seed = (self.seed*1103515245 + 12345) & 0x7fffffff
        return self.seed / 2147483648.0

    def _rest(self):
        self.name = None
        self.started = BigWorld.time()
        self.due = self.started - 5.0*math.log(1.0 - self._random())

    def sample(self, gender):
        frames = _FRAMES[('char_human_f_body', 'char_human_m_body')[gender]]
        now = BigWorld.time()
        if self.name is not None and (now-self.started)*30.0 >= frames[self.name]:
            self._rest()
        elif self.name is None and now >= self.due:
            self.name = GESTURES[int(self._random()*len(GESTURES))]
            self.started = now
        phase = (now-self.started)*30.0/frames[self.name or 'idle001']
        return self.name or 'idle001', phase % 1.0


_preview = None


def preview(gender):
    """(clip, phase) of the pilot standing in the character menu."""
    global _preview
    if _preview is None:
        _preview = Preview()
    return _preview.sample(gender)


def _playing(model, track=0):
    action = model.active.get(track)
    if action is None:
        return '', 0.0
    return action.name, action.phase()


def animation(entity):
    """(authored action name, phase in [0,1]) for the model named by key().

    An empty name selects the default idle of that model. The renderer owns
    the crossfade between names, the rider, the jets and the rotor blades.
    """
    model = entity.model
    if not model:
        return '', 0.0
    if hasattr(entity, 'cm'):
        clip, phase = _playing(model)
        if clip:
            return clip, phase
        if model is not entity.cm._body:
            if entity.mountBegan is not None:
                progress = (BigWorld.time() - entity.mountBegan) * .3
                if progress < 1. and entity.ph_name == 'Bike' and abs(entity.motion.speed) < 1.:
                    return 'getonbike001', progress
                entity.mountBegan = None
            poses = _PLANE_POSES if entity.ph_name == 'Plane' else _BIKE_POSES
            return (model.pose if model.pose in poses else poses[0]), 0.0
        if entity._leap is not None:
            return entity._leap.clip, entity._leap.phase
        motor = model.motors[0]
        # The first frame after a dismount still carries the riding match.
        if motor.lastMatch in (None, 'onbike_idle001'):
            return 'idle001', 0.0
        return motor.lastMatch, motor.phase
    if hasattr(entity, 'crystalModel'):
        if entity.itemType == 1:
            return _playing(model, 1)
        return _playing(entity.crystalModel)
    return _playing(model)


_EFFECTS = {'vfx-crystalpickup': 'fx_crystal', 'vfx-groundboost-posts': 'fx_boost',
            'vfx-airbooster': 'fx_boost_air', 'vfx-groundboost002': 'fx_boost_2'}


def effects(entity):
    """[(key, position, clip, phase)] of authored pickup models now playing.

    They take the orientation of the entity.
    """
    result = []
    if entity.model:
        for node in entity.model.nodes.values():
            for item in node.attachments:
                if isinstance(item, Model) and item.visible and item.asset in _EFFECTS:
                    clip, phase = _playing(item)
                    if clip:
                        result.append((_EFFECTS[item.asset], tuple(node.position), clip, phase))
    return result


def key(entity):
    model = entity.model
    if not model or not model.visible:
        return None
    if hasattr(entity, 'cm'):
        if model is entity.cm._body:
            return 'avatar'
        return 'plane' if entity.ph_name == 'Plane' else 'bike'
    if hasattr(entity, 'crystalModel'):
        if entity.itemType == 1:
            return 'crystal_air' if entity.crystalModel.visible else 'crystal_holder'
        return 'crystal' if entity.crystalModel.visible else None
    if hasattr(entity, 'boostType'):
        return ('boost', 'boost_air', 'boost_2')[entity.boostType]
    if hasattr(entity, 'vendorType'):
        return 'vendor_human' if entity.vendorType == 1 else 'vendor'
    if model.asset == 'lists':
        return 'console'
    raise ValueError('unmapped actor model: ' + model.asset)
