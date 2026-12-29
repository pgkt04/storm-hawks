"""Local BigWorld compatibility bindings for the verified client modules. CPython 2.5."""
import sys
import math
import BigWorld
import Math
import Pixie
import ResMgr
import racing
import skyhost
import profile
from __main__ import space


class Vector3(object):
    __slots__ = ('x', 'y', 'z')

    def __init__(self, x=0., y=None, z=None):
        if y is None:
            if isinstance(x, (int, float)):
                y = z = 0.
            else:
                x, y, z = x
        self.x, self.y, self.z = float(x), float(y), float(z)

    def __getitem__(self, index):
        return (self.x, self.y, self.z)[index]

    def __len__(self):
        return 3

    def __repr__(self):
        return '(%.4f, %.4f, %.4f)' % tuple(self)

    def __add__(self, other):
        x, y, z = other
        return Vector3(self.x+x, self.y+y, self.z+z)

    def __sub__(self, other):
        x, y, z = other
        return Vector3(self.x-x, self.y-y, self.z-z)

    def __mul__(self, scalar):
        return Vector3(self.x*scalar, self.y*scalar, self.z*scalar)

    __rmul__ = __mul__
    __radd__ = __add__

    def length(self):
        return math.sqrt(self.x*self.x+self.y*self.y+self.z*self.z)


class Matrix(object):
    def __init__(self):
        self.setIdentity()

    def setIdentity(self):
        self.translation = Vector3()
        self.yaw = self.pitch = self.roll = 0.

    def set(self, source):
        self.translation = Vector3(source.applyToOrigin())
        self.yaw, self.pitch, self.roll = source.yaw, source.pitch, source.roll

    def applyToOrigin(self):
        return self.translation

    def applyPoint(self, point):
        return self.translation + self.applyVector(point)

    def applyVector(self, point):
        return actors.Transform(self).applyVector(point)

    def lookAt(self, origin, forward, up):
        self.translation = Vector3(origin)
        self.yaw = math.atan2(forward.x, forward.z)
        self.pitch = math.atan2(forward.y, math.hypot(forward.x, forward.z))
        self.roll = 0.


class Product(object):
    def applyToOrigin(self):
        return self.b.applyPoint(self.a.applyToOrigin())

    translation = property(applyToOrigin)

    def applyPoint(self, v):
        return self.b.applyPoint(self.a.applyPoint(v))


Math.Vector3, Math.Matrix, Math.MatrixProduct = Vector3, Matrix, Product
# Actor transforms import Vector3 from the live Math module at class creation.
actors = __import__('actors')


class Cursor(object):
    def __init__(self):
        self.matrix = Matrix()
        self.mode = 'mouse'

    def yawPitch(self, yaw, pitch=0):
        self.matrix.yaw = yaw
        self.matrix.pitch = pitch

    def select(self, mode):
        if mode not in ('direction', 'mouse', 'none'):
            raise ValueError('unknown cursor type')
        self.mode = mode


class Projection(object):
    def __init__(self):
        self.fov = 1.0
        self.farPlane = 1500.

    def rampFov(self, angle, duration):
        if duration:
            raise ValueError('non-instant FOV ramp')
        self.fov = float(angle)


class Camera(object):
    def __init__(self):
        self.invViewMatrix = Matrix()
        self.preferredPos = (0., 1.8, -5.2)
        self.viewOffset = (0., 1.3, 0.)
        self.timeMultiplier = 30.

    def set(self, matrix):
        self.invViewMatrix = matrix


class Target(object):
    def __init__(self):
        self.isEnabled = False
        self.include = ()

    def caps(self, *tags):
        self.include = tags

    def __call__(self):
        if not self.isEnabled or not state.player:
            return None
        origin = state.player
        near = [(tuple_distance(origin, other), other) for other in BigWorld.entities.values()
                if other.spaceID == origin.spaceID and other != self.exclude
                and set(self.include).intersection(getattr(other, 'targetCaps', []))]
        if near and min(near)[0] <= self.maxDistance:
            return min(near)[1]
        return None


def tuple_distance(a, b):
    return (a.position-b.position).length()


class SoundHandle(object):
    def __init__(self, key):
        self.key = key

    def play(self):
        skyhost.sound(self.key, 1)

    def stop(self):
        skyhost.sound(self.key, 0)


def play_sound(key):
    handle = SoundHandle(key)
    handle.play()
    return handle


class Resource(object):
    def readString(self, key):
        return {'player/entityType': 'Avatar'}[key]

    def readVector3(self, key):
        if key != 'player/startDirection':
            raise KeyError(key)
        return Vector3(skyhost.direction())

    def child(self, index):
        return self.settings[index]

    def open(self, name):
        if name != 'SHOConfig.xml':
            raise IOError('unknown profile setting: '+name)
        return self

    def save(self):
        skyhost.write_save('sound.dat', self.settings[2].asString)


class Setting(object):
    def __init__(self, text):
        self.asString = text


class World(object):
    def __init__(self):
        self.time = 0.
        self.callbacks = {}
        self.serial = 0
        self.entities = {}
        self.control = set()
        self.shadows = set()
        self.spaces = {}
        self.next_id = 1 << 30
        self.player = None
        self.menu = None
        self.queued = False
        self.cursor = Cursor()
        self.projection = Projection()
        self.eye = Camera()
        self.name = ''
        self.notice = ''
        self.ready = False

    def callback(self, delay, fun):
        if not callable(fun) or not 0. <= delay < 86400 or len(self.callbacks) > 4096:
            raise ValueError('invalid callback')
        self.serial += 1
        self.callbacks[self.serial] = (self.time+delay, fun)
        return self.serial

    def cancel(self, ref):
        del self.callbacks[ref]

    def pump(self, dt):
        self.time += dt
        due = sorted((item[0], key) for key, item in self.callbacks.items() if item[0] <= self.time)
        for when, key in due:
            if key in self.callbacks:
                self.callbacks.pop(key)[1]()

    def create_space(self):
        self.serial += 1
        self.spaces[self.serial] = None
        return self.serial

    def map_space(self, space_id, matrix, name):
        if matrix is not None or space_id not in self.spaces or name not in ('spaces/saharr_test_2', 'spaces/cave_track'):
            raise ValueError('unsupported geometry mapping')
        self.ready = False
        skyhost.scene(name[7:])
        self.spaces[space_id] = self.name = name[7:]
        self.ready = True
        return space_id

    def load_status(self, space_id):
        if space_id != -1 and self.spaces[space_id] != self.name:
            return 0.
        return float(self.ready)

    def create(self, kind, space_id, vehicle, xyz, ypr, properties):
        if vehicle or self.spaces[space_id] != self.name:
            raise ValueError('no active space for entity')
        if kind == 'SpaceViewer':
            obj = actors.Entity()
        else:
            if kind not in ('Avatar', 'Vendor', 'Console', 'Race_Crystal', 'Race_Boost'):
                raise ValueError('no local entity type: '+kind)
            obj = getattr(__import__(kind), kind)()
        obj.id = self.next_id
        self.next_id += 1
        obj.spaceID = space_id
        obj.position = Vector3(xyz)
        obj.yaw, obj.pitch, obj.roll = ypr
        for k, value in properties.items():
            if k in ('id', 'spaceID', 'cell', 'position', 'physics', 'model') or k.startswith('_'):
                raise ValueError('invalid property: '+k)
            setattr(obj, k, value)
        self.entities[obj.id] = obj
        if kind not in ('Avatar', 'SpaceViewer') and not racing.on_enter(obj):
            obj.enterWorld()
        return obj.id

    def current(self, *args):
        if not args:
            return self.player
        obj, = args
        if obj is not None:
            import Avatar
            if self.entities.get(obj.id) is not obj or not isinstance(obj, Avatar.Avatar):
                raise ValueError('player not attached')
            obj.__class__ = Avatar.PlayerAvatar
            obj.info_gui = Layer()
            obj.motion = Motion(obj)
        self.player = obj

    def grant(self, entity, active):
        if self.entities.get(entity.id) is not entity:
            raise ValueError('not a local entity')
        if active:
            self.control.add(entity.id)
        else:
            self.control.discard(entity.id)

    def camera(self, *args):
        if args:
            self.eye, = args
        return self.eye

    def graphics(self, key, value):
        if key != 'BLOOM_FILTER' or value not in (0, 1):
            raise ValueError('unsupported local graphics setting')
        self.bloom = value


state = World()


class Layer(object):
    def __init__(self, **attributes):
        self.__dict__.update(attributes)
        self.selected = 0
        self.visible = True
        self.fields = {}

    def set(self, key, value):
        self.fields[key] = value

    def click_char(self, index):
        if not self.visible:
            return
        self.selected = index
        self.scene.choose(self.chardata[index])

    def hide(self):
        self.visible = False

    def cleanup(self):
        self.hide()
        self.fields.clear()


def create_layer(name, z, owner, **values):
    if name not in ('CharSelection', 'target_npc'):
        raise ValueError('unsupported local layer: '+name)
    return Layer(depth=z, owner=owner, **values)


class Preview(object):
    def __init__(self, viewer):
        self.viewer = viewer
        self.selected = None
        state.menu = self

    def choose(self, pilot):
        self.selected = pilot

    def _destroy(self):
        del state.entities[self.viewer.id]
        del state.spaces[self.viewer.spaceID]
        state.menu = None


class Handler(object):
    def __init__(self):
        self.data = Layer()
        self.data.mode = None

    def continueWith(self, mode):
        if self.data.mode is not None:
            self.data.mode.cleanup()
        self.data.mode = mode


class Mode(object):
    def __init__(self, handler, destination=None):
        self.layers = {'race': racing.layer}
        self.destination = destination
        self.progress = 0.
        self.focus = None

    def setProgress(self, progress, time=0.):
        self.progress = progress
        if progress >= 1 and self.destination == 'WorldMode':
            self.destination = None
            if state.player and not racing.info()['gates']:
                BW.changeMode('WorldMode')

    def cleanup(self):
        self.layers.clear()

    def select_nothing(self):
        self.focus = None

    def targetBlur(self, target):
        self.focus = None


class Loading(Mode):
    def fade(self):
        self.progress = 1.


class Latency(object):
    # A local world never has a server connection whose RTT can be sampled.
    value = None


def boot():
    global BW, handlers
    for name in ('Entity', 'Model', 'AvatarFilter', 'PlayerAvatarFilter', 'AvatarDropFilter',
                 'DumbFilter', 'FootTrigger', 'Servo'):
        setattr(BigWorld, name, getattr(actors, name))
    Pixie.create = actors.create
    config = Resource()
    sound = 'Off' if skyhost.read_save('sound.dat') == 'Off' else 'On'
    config.settings = {1: Setting('Offline'), 2: Setting(sound)}
    if sound == 'Off':
        skyhost.volume(0.)
    ResMgr.openSection = config.open
    BigWorld.__dict__.update(player=state.current, entities=state.entities, controlEntity=state.grant,
        createSpace=state.create_space, addSpaceGeometryMapping=state.map_space, createEntity=state.create,
        time=lambda: state.time, serverTime=lambda: state.time, LatencyInfo=Latency,
        callback=state.callback, cancelCallback=state.cancel, spaceLoadStatus=state.load_status,
        sound=SoundHandle, playSound=play_sound, setMasterVolume=skyhost.volume,
        target=Target(), CursorCamera=Camera, FlexiCam=Camera, camera=state.camera,
        dcursor=lambda: state.cursor, projection=lambda: state.projection, setGraphicsSetting=state.graphics,
        addShadowEntity=state.shadows.add, delShadowEntity=state.shadows.discard,
        addPot=racing.addPot, delPot=racing.delPot)
    space('Bitcasters.CharacterModel', Skyride=actors.Skyride, HumanCharacter=actors.HumanCharacter)
    space('Bitcasters.layers.Factory', create=create_layer, dialog=racing.dialog)
    space('KeyHandler', KeyHandler=Handler)
    space('CharCreationScene', CharCreationScene=Preview)
    sys.modules['cursor'] = space('Bitcasters.mode.cursor', cursor=state.cursor.select)
    # The original offline personality resolves its menu classes as modules.
    import Bitcasters.mode.Mode
    sys.modules['Mode'] = Bitcasters.mode.Mode
    space('Bitcasters.mode.Loading', Loading=Loading)
    space('Bitcasters.mode.WorldMode', WorldMode=Mode)
    space('Bitcasters.mode.RaceMode', RaceMode=Mode)
    Bitcasters.mode.__all__ = ['Loading', 'WorldMode', 'RaceMode']
    import BWPersonality
    BW = BWPersonality
    BW.add_gold = racing.reward_policy(BW.add_gold)
    import Bitcasters.mode.CharSelection
    BW.CharSelection = Bitcasters.mode.CharSelection
    import Bitcasters.mode.handlers
    handlers = Bitcasters.mode.handlers
    BW.init(config, None, None, Layer(script=Loading(None)))
    if BW.storage().offlineSpaceName != 'saharr_test_2' or BW.CM.server:
        raise RuntimeError('refusing any nonlocal session')
    characters = profile.characters()
    if not characters:
        raise ValueError('no valid pilot')
    state.pilot = characters[0]


class Motion(object):
    def __init__(self, player):
        self.vertical = self.speed = 0.
        self.stamp = player.teleportSerial
        self.last_safe = Vector3(player.position)
        self.grounded = False

    def step(self, p, dt, turn, forward, pitch, jump, strafe, look):
        if p.id not in state.control:
            raise RuntimeError('physics input without control')
        if self.stamp != p.teleportSerial:
            self.__init__(p)
        body = p.physics
        riding = p.ph_name in ('Bike', 'Plane')
        flying = p.ph_name == 'Plane'
        if p.ph_name == 'Dummy':
            self.speed = 0.
            actors.tick(p, dt)
            return
        p.ph.setDirection(turn if riding else strafe, forward)
        p.user.update()
        if riding:
            p.ph.checkAnims()
        steer = (body.turn * (1.8 if flying else 1.6) if riding else turn*2.35)
        p.yaw = (p.yaw + dt*steer + (0 if riding else look) + math.pi) % (2*math.pi)-math.pi
        state.cursor.yawPitch(p.yaw)
        if riding:
            p.roll += (steer * (-0.22 if flying else -0.08) - p.roll) * min(1., dt*6)
        else:
            # Facing changes on foot rotate about the vertical axis only.
            # Clear any residual bank immediately when the pilot dismounts.
            p.roll = 0.
        if flying:
            p.pitch += (pitch*.92 - p.pitch)*min(1., 7.*dt)
        else:
            p.pitch = 0.
        pos = p.position
        if riding:
            target = min(85., body.thrust*13.5)
            if body.brake > 0:
                target = -min(15., body.brake*6.)
            if body.thrust >= p.ph.BOOST_THRUST:
                self.speed = target
            else:
                delta = target-self.speed
                self.speed += delta * min(1., dt*(2.4 if delta < 0 else 3.4))
            step = self.speed * dt * math.cos(p.pitch)
        else:
            self.speed = body.velocity.z
            step = self.speed * dt
        side = 0 if riding else body.velocity.x*dt
        x = pos.x + step*math.sin(p.yaw)+side*math.cos(p.yaw)
        z = pos.z + step*math.cos(p.yaw)-side*math.sin(p.yaw)
        ground = skyhost.floor(x, pos.y, z, 140., 1.1)
        if flying:
            self.vertical = self.speed*math.sin(p.pitch)
            if ground is not None:
                # The hover spring is not a hard floor. Pitch-down is needed
                # to enter the narrow mine tunnels; actual contact stays solid.
                clearance = ground + body.ripperDesiredHeightFromGround-pos.y
                if clearance > 0. and pitch >= 0.:
                    self.vertical = max(self.vertical, min(16., clearance*3.))
                elif ground > pos.y-1.25:
                    self.vertical = max(self.vertical, (ground+1.25-pos.y)*3.)
        else:
            if jump and self.grounded and not actors.jump(p):
                self.vertical = 8.5 if not riding else 11.
                play_sound('effects/jump')
            self.vertical = max(-48., self.vertical - dt*(body.ripperGravity if riding else 24.))
        y = min(280., pos.y+dt*self.vertical)
        self.grounded = False
        if ground is not None and not flying:
            hover = body.ripperDesiredHeightFromGround if riding else 0.
            if y <= ground+hover and self.vertical <= 0:
                self.grounded = True
                y = ground+hover
                self.vertical = 0.
        new = Vector3(skyhost.move(pos.x, pos.y, pos.z, x, y, z, 0.32 if not riding else 0.46,
                                   1.6 if not riding else 1.2))
        if new.y < -95 or abs(new.x) > 990 or abs(new.z) > 990:
            body.teleport(self.last_safe, (p.yaw, 0., 0.))
            state.notice = 'Recovered to last landing'
            racing.reset_motion()
        else:
            p.position = new
            if self.grounded and not flying:
                self.last_safe = Vector3(new)
        actors.tick(p, dt)


def roster():
    """Detach the last world and reconstruct the selection from the current save."""
    if state.player is None or racing.info()['gates'] or racing.info()['custom']:
        return 'Return to town first.'
    from Bitcasters.RepeatedTask import RepeatedTask
    import Sound
    for name in Sound.SoundListPlaying.keys():
        Sound.StopContinuousEffect(name)
    # Every timer and repeated task belongs to the retiring world, including
    # delayed vendor spawns and action completions. Reinstall the one pump.
    state.callbacks.clear()
    RepeatedTask.tasks.clear()
    RepeatedTask.run()
    state.entities.clear()
    state.shadows.clear()
    state.control.clear()
    state.spaces.clear()
    state.player = None
    state.queued = False
    state.notice = ''
    state.pilot = profile.characters()[0]
    from ConnectionManager import ConnectionManager
    from Bitcasters.mode.Prelogin import FakeAccount
    BW.CM = ConnectionManager('')
    BW.CM.account = FakeAccount()
    BW.CM.account.loaded(())
    return ''


def _request(request):
    fields = request.split('|')
    if fields[0] not in ('pilots', 'wardrobe', 'town', 'social', 'track'):
        raise ValueError('Unknown panel')
    return __import__(fields[0]), fields[1:]


def query(request):
    module, parts = _request(request)
    return module.query(parts)


def command(request):
    if request == 'roster':
        return roster()
    module, parts = _request(request)
    return module.command(parts)


def action(key):
    if key == 'play':
        if state.player is None:
            state.queued = True
        else:
            racing.accept()
        return
    p = state.player
    if not p or racing.controls_locked():
        return
    state.notice = ''
    info = racing.info()
    if key == 'quit_race':
        racing.abandon()
    elif not info['custom'] and not info['gates'] and key in ('race', 'cave'):
        racing.begin(int(key == 'cave'))
    elif key == 'home':
        if racing.recover():
            return
        if not info['gates']:
            handlers.teleportToSafeStartingPos()
            racing.reset_motion()
    elif p.ph_name != 'Dummy' and not p.transforming:
        if key == 'walk' and not p.mountType:
            p.walk()
        elif key == 'run' and not p.mountType:
            p.run()
        elif key == 'turbo' and not p.mountType and not info['custom'] and not info['gates']:
            handlers.toggleTurboMode()
            racing.notify('Turbo on' if p.ph._turbo else 'Turbo off')
        elif key == 'mount' and not info['gates']:
            handlers.toggleRideInstabike()
            if p.mountType:
                p.mountBegan = state.time
        elif key == 'plane':
            p.mountBegan = None
            handlers.transformBike()
        elif key == 'dismount' and p.mountType and not info['gates']:
            p.user.setVehicle(0, 'Biped')
            p.user.instabike = 0
        elif key == 'boost' and p.mountType and not info['gates']:
            p.boost()
        elif key == 'position':
            import keys
            p.handleKeyEvent(True, keys.KEY_SPACE, 0)


def update(dt, turn, forward, pitch, jump, strafe, look):
    state.pump(dt)
    if state.queued and state.menu and state.menu.selected:
        state.queued = False
        BW.do('click_done')
    p = state.player
    if p is not None:
        # Keep the script clock and outstanding animation callbacks alive,
        # but stop driving the race avatar as soon as the run is over.
        if racing.controls_locked():
            p.motion.speed = 0.
            actors.tick(p, dt)
        else:
            p.motion.step(p, dt, turn, forward, pitch, jump, strafe, look)
        racing.tick(dt)
        if len(state.spaces) > 1 and not racing.info()['gates']:
            # Release only unloaded spaces. A race retains the previous avatar
            # for the script-controlled return and account transfer.
            for entity in state.entities.values():
                if entity.spaceID != p.spaceID:
                    if hasattr(entity, 'thread'):
                        entity.thread.suspend()
                    state.control.discard(entity.id)
                    state.shadows.discard(entity)
                    del state.entities[entity.id]
            state.spaces = {p.spaceID: state.name}
    return snapshot()


def snapshot():
    import pilots
    report = racing.info()
    report['appearance'] = pilots.appearance()
    p = state.player
    rendered = []
    if p is None:
        pilot = state.menu.selected if state.menu and state.menu.selected else state.pilot
        report.update(mode='menu', name=pilot['name'], gold=pilot.get('offline', {}).get('gold', 0),
                      player=(-170., 0., 354.), heading=0., speed=0., vehicle='avatar', pitch=0.)
        yaw, clip, phase = pilots.preview()
        rendered.append(('avatar', report['player'], yaw, 0., 0., clip, phase, True))
    else:
        mode = 'results' if report['result'] else 'race' if report['gates'] else 'world'
        kind = 'plane' if p.ph_name == 'Plane' else 'bike' if p.mountType else 'avatar'
        report.update(mode=mode, name=p.name, gold=p.gold, player=tuple(p.position), heading=p.yaw,
                      speed=abs(p.motion.speed), vehicle=kind, pitch=p.pitch)
        for entity in state.entities.values():
            if entity.spaceID != p.spaceID or racing.hides(entity):
                continue
            key = actors.key(entity)
            if key:
                clip, phase = actors.animation(entity)
                rendered.append((key, tuple(entity.position), entity.yaw, entity.pitch, entity.roll,
                                 clip, phase, entity is p))
            if hasattr(entity, 'crystalModel') or hasattr(entity, 'boostType'):
                for fx, at, action, progress in actors.effects(entity):
                    rendered.append((fx, at, entity.yaw, entity.pitch, entity.roll, action, progress, False))
    notice = 'Loading pilot...' if state.queued else state.notice or racing.notice()
    report.update(actors=rendered, seconds=state.time, space=state.name, notice=notice)
    return report
