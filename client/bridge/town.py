"""Offline world menu actions for the local player (Python 2.5)."""


def query(parts):
    import Sound
    if parts:
        return []
    return [['sound', Sound.SoundFlag]]


def command(parts):
    import compat
    player = compat.state.player
    if player is None or compat.racing.busy() or compat.racing.course() is not None:
        return 'Return to town first.'
    if len(parts) == 2:
        verb, name = parts
        if verb == 'sound' and name in ('On', 'Off'):
            import Sound
            Sound.TurnSound(name)
            return ''
        if verb == 'gesture' and name in ('bowing001', 'wave001', 'fistpump001', 'defeat001'):
            return compat.actors.gesture(player, name)
    return 'Unknown town action.'
