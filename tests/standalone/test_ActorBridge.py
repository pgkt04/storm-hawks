"""Call run(actors) in the embedded host after installing Math and BigWorld."""
import math


def run(actors):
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
    # crossing two contact boundaries in one host tick must deliver both.
    player.physics.velocity = (0, 0, 9)
    actors.tick(player, 0.5)
    assert not feet and actors.key(player) == 'avatar'
    player.position = vec(0, 0, 4.5)
    actors.tick(player, 0.5)
    assert feet == [1, 0] and actors.key(player) == 'avatar_run_1'
    player.physics.teleport((5, 2, 8), (math.pi/2, 0, 0))
    actors.tick(player, 0.02)
    assert feet == [1, 0] and actors.key(player) == 'avatar'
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
