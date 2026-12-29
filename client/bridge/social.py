"""Friends, phrase chat and signed trades between the pilots saved on this computer.

Only one pilot is in the world at a time. Whatever is addressed to another
pilot waits in social.dat until the player enters the town as that pilot.
"""

import sys

import profile
import skyhost
import wardrobe
import Bitcasters.mode.chat as chat
from Util import WHISPER, YELL, FRIENDS

# ChatConsole keeps 30 lines and the trade window has four cells on each side.
_LINES = 30
_CELLS = 4
_OFFERS = 8
_BUDGET = 65536
_STATES = ('open', 'settling', 'done', 'declined', 'withdrawn', 'countered', 'void')
_CHANNELS = {'town': YELL, 'friends': FRIENDS, 'to': WHISPER}
_DAMAGED = 'The local social log could not be read. It has been left unchanged.'


class _Refused(Exception):
    pass


def _phrases(menu='__root__', path=()):
    rows = []
    for i, label in enumerate(getattr(chat, menu)):
        here = path + (i,)
        leaf = not label.endswith(' >')
        rows.append((here, label, leaf))
        if not leaf:
            rows.extend(_phrases(label[:-2], here))
    return rows


_TREE = _phrases()
_SPOKEN = dict([(path, label) for path, label, leaf in _TREE if leaf])


# Names may hold separators or non-ASCII characters. Requests and social.dat
# carry four hex digits per character instead (at most 60 for a legal name).
def _key(name):
    return ''.join(['%04x' % ord(c) for c in name])


def _name(key):
    codes = [int(key[i:i + 4], 16) for i in range(0, len(key), 4)]
    return ''.join([chr(n) for n in [n if 32 <= n < 127 else 63 for n in codes]])


def _pilots():
    """Saved pilots as key -> profile name; ambiguous names cannot be addressed."""
    names = {}
    repeated = set()
    for pilot in profile.characters():
        key = _key(pilot['name'])
        if key in names:
            repeated.add(key)
        names[key] = pilot['name']
    for key in repeated:
        del names[key]
    return names


def _require(ok):
    if not ok:
        raise ValueError('invalid social record')


def _whole(n, low, high):
    _require(type(n) in profile._INTEGER_TYPES and low <= n <= high)


def _address(key):
    _require(type(key) is str and 4 <= len(key) <= 60 and len(key) % 4 == 0)
    _require(not key.strip('0123456789abcdef'))


def _row(record, fields):
    _require(type(record) is dict and sorted(record) == sorted(fields))


def _side(items):
    _require(type(items) is list and len(items) <= _CELLS)
    slots = set()
    for entry in items:
        _require(type(entry) is list and len(entry) == 2)
        slot, packed = entry
        _whole(slot, 16, 255)
        _require(slot not in slots)
        slots.add(slot)
        wardrobe.unpack(packed)


def _serials(rows, following):
    last = 0
    for row in rows:
        _whole(row['id'], last + 1, following - 1)
        last = row['id']


def _parse(text):
    if not text:
        return {'version': 1, 'next': 1, 'friends': [], 'seen': [], 'mail': [], 'trades': []}
    data = profile.literal(text)
    _row(data, ('version', 'next', 'friends', 'seen', 'mail', 'trades'))
    _require(data['version'] == 1)
    _whole(data['next'], 1, 1 << 31)
    for field in ('friends', 'seen', 'mail', 'trades'):
        _require(type(data[field]) is list)
    for pair in data['friends']:
        _require(type(pair) is list and len(pair) == 2 and pair[0] != pair[1])
        _address(pair[0])
        _address(pair[1])
    for pair in data['seen']:
        _require(type(pair) is list and len(pair) == 2)
        _address(pair[0])
        _whole(pair[1], 0, data['next'] - 1)
    for letter in data['mail']:
        _row(letter, ('id', 'from', 'to', 'how', 'code'))
        _address(letter['from'])
        _require(type(letter['to']) is list and type(letter['code']) is list)
        for key in letter['to']:
            _address(key)
        _whole(letter['how'], WHISPER, FRIENDS)
        _require(letter['how'] != WHISPER or len(letter['to']) == 1)
        for step in letter['code']:
            _whole(step, 0, 99)
        _require(tuple(letter['code']) in _SPOKEN)
    for trade in data['trades']:
        _row(trade, ('id', 'from', 'to', 'give', 'get', 'state', 'news', 'landing'))
        _address(trade['from'])
        _address(trade['to'])
        _require(trade['from'] != trade['to'] and trade['state'] in _STATES)
        _whole(trade['news'], 0, 1)
        _side(trade['give'])
        _side(trade['get'])
        _require(trade['give'] or trade['get'])
        landing = trade['landing']
        _require(type(landing) is list and len(landing) == 2)
        for slots, items in zip(landing, (trade['give'], trade['get'])):
            _require(type(slots) is list)
            _require(len(slots) == (len(items) if trade['state'] == 'settling' else 0))
            for slot in slots:
                _whole(slot, 16, 255)
    _serials(data['mail'], data['next'])
    _serials(data['trades'], data['next'])
    return data


def _store(data):
    while True:
        text = repr(data)
        if len(text) <= _BUDGET:
            break
        closed = [t for t in data['trades'] if t['state'] not in ('open', 'settling')]
        if data['mail']:
            del data['mail'][0]
        elif closed:
            data['trades'].remove(closed[0])
        else:
            raise _Refused('Too many trade offers are waiting. Answer or withdraw one first.')
    skyhost.write_save('social.dat', text)


def _trim(rows, owner):
    old = [row for row in rows if row['from'] == owner
           and row.get('state', '') not in ('open', 'settling')]
    for row in old[:-_LINES]:
        rows.remove(row)


def _holds(account, items):
    for slot, packed in items:
        if slot not in account.inventory or wardrobe.pack(account.inventory[slot]) != packed:
            return False
    return True


def _account(ledger, names, key):
    if key not in names:
        raise _Refused('%s is no longer saved on this computer.' % _name(key))
    return ledger.account(names[key])


def _settle(data):
    """Close trades interrupted between the player.dat and social.dat writes.

    The journal entry precedes the exchange, so its landing slots show whether
    the goods moved. It never becomes open again, hence cannot run twice.
    """
    pending = [t for t in data['trades'] if t['state'] == 'settling']
    if not pending:
        return
    ledger = wardrobe.Ledger()
    names = _pilots()
    for trade in pending:
        moved = True
        for key, items, slots in ((trade['to'], trade['give'], trade['landing'][0]),
                                  (trade['from'], trade['get'], trade['landing'][1])):
            goods = [[slot, packed] for slot, (_, packed) in zip(slots, items)]
            moved = moved and (not goods or key in names
                               and _holds(ledger.account(names[key]), goods))
        trade['state'] = moved and 'done' or 'void'
        trade['landing'] = [[], []]
    _store(data)


def _load():
    text = skyhost.read_save('social.dat')
    try:
        data = _parse(text)
    except ValueError:
        raise _Refused(_DAMAGED)
    _settle(data)
    return data


def _me():
    import compat
    player = compat.state.player
    if player is None:
        raise _Refused('Enter the town as a pilot first.')
    return _key(player.name)


def _friends(data, me):
    return [pair[1] for pair in data['friends'] if pair[0] == me]


def _seen(data, me):
    for pair in data['seen']:
        if pair[0] == me:
            return pair
    return [me, 0]


def _serial(data):
    n = data['next']
    data['next'] = n + 1
    return n


def _say(data, me, channel, *rest):
    if channel not in _CHANNELS or len(rest) != 1 + (channel == 'to'):
        raise _Refused('Unknown chat channel.')
    steps = rest[-1].split('.')
    if [s for s in steps if not s.isdigit() or len(s) > 2] or \
            tuple([int(s) for s in steps]) not in _SPOKEN:
        raise _Refused('Unknown phrase.')
    names = _pilots()
    if channel == 'to':
        audience = [rest[0]]
        if rest[0] not in names or rest[0] == me:
            raise _Refused('Choose another saved pilot.')
    elif channel == 'friends':
        audience = [key for key in _friends(data, me) if key in names]
        if not audience:
            raise _Refused('There is no saved pilot on your friends list.')
    else:
        audience = [key for key in sorted(names) if key != me]
    data['mail'].append({'id': _serial(data), 'from': me, 'to': audience,
                         'how': _CHANNELS[channel], 'code': [int(s) for s in steps]})
    _trim(data['mail'], me)
    _store(data)


def _friend(data, me, key):
    if key == me or key not in _pilots():
        raise _Refused('Choose another saved pilot.')
    if key not in _friends(data, me):
        data['friends'].append([me, key])
        _store(data)


def _unfriend(data, me, key):
    if key in _friends(data, me):
        data['friends'].remove([me, key])
        _store(data)


def _pick(account, text):
    fields = [s for s in text.split(',') if s]
    slots = [int(s) for s in fields if s.isdigit() and len(s) <= 3]
    if len(slots) != len(fields) or len(slots) > _CELLS or \
            len(set(slots)) != len(slots) or [n for n in slots if n < 16]:
        raise _Refused('Choose up to four bag items on each side.')
    result = []
    for slot in slots:
        if slot not in account.inventory:
            raise _Refused('An item you chose is no longer in the bag.')
        result.append([slot, wardrobe.pack(account.inventory[slot])])
    return result


def _open(data, me, text, incoming):
    for trade in data['trades']:
        if str(trade['id']) == text and me in (trade['from'], trade['to']):
            if trade['state'] != 'open':
                raise _Refused('That offer has already been closed.')
            if incoming and trade['to'] != me:
                raise _Refused('Only the other pilot can answer that offer.')
            return trade
    raise _Refused('That offer no longer exists.')


def _close(trade, state, news):
    trade['state'] = state
    trade['news'] = news


def _offer(data, me, key, give, get, replaces=''):
    """The proposer signs exact items; any change of terms is a new offer."""
    names = _pilots()
    if key == me:
        raise _Refused('Choose another saved pilot.')
    ledger = wardrobe.Ledger()
    mine = _pick(_account(ledger, names, me), give)
    theirs = _pick(_account(ledger, names, key), get)
    if not mine and not theirs:
        raise _Refused('Choose at least one item.')
    if replaces:
        old = _open(data, me, replaces, False)
        if key not in (old['from'], old['to']):
            raise _Refused('That offer belongs to another pilot.')
        _close(old, old['from'] == me and 'withdrawn' or 'countered', 0)
    waiting = [t for t in data['trades'] if t['from'] == me and t['state'] == 'open']
    if len(waiting) >= _OFFERS:
        raise _Refused('Withdraw one of your waiting offers first.')
    data['trades'].append({'id': _serial(data), 'from': me, 'to': key, 'give': mine, 'get': theirs,
                           'state': 'open', 'news': 0, 'landing': [[], []]})
    _trim(data['trades'], me)
    _store(data)


def _accept(data, me, text):
    trade = _open(data, me, text, True)
    ledger = wardrobe.Ledger()
    names = _pilots()
    source = _account(ledger, names, trade['from'])
    target = _account(ledger, names, me)
    if not _holds(source, trade['give']) or not _holds(target, trade['get']):
        raise _Refused('Some of these items are no longer in the bag. Nothing was traded.')
    # Vacate both sides before placing anything, so full bags can still swap.
    outgoing = [[owner.inventory.pop(slot) for slot, _ in items]
                for owner, items in ((source, trade['give']), (target, trade['get']))]
    for owner, items, landing in ((target, outgoing[0], trade['landing'][0]),
                                  (source, outgoing[1], trade['landing'][1])):
        for item in items:
            slot = wardrobe.free_slot(owner.inventory)
            if slot is None:
                raise _Refused('There is not enough room in the bag. Nothing was traded.')
            owner.inventory[slot] = item
            landing.append(slot)
    _close(trade, 'settling', 1)
    _store(data)
    ledger.commit()
    trade['state'] = 'done'
    trade['landing'] = [[], []]
    _store(data)


def _decline(data, me, text):
    _close(_open(data, me, text, True), 'declined', 1)
    _store(data)


def _withdraw(data, me, text):
    trade = _open(data, me, text, False)
    if trade['from'] != me:
        raise _Refused('Only the pilot who made that offer can withdraw it.')
    _close(trade, 'withdrawn', 0)
    _store(data)


def _read(data, me):
    changed = False
    latest = max([0] + [m['id'] for m in data['mail'] if me in m['to']])
    seen = _seen(data, me)
    if latest > seen[1]:
        if seen not in data['seen']:
            data['seen'].append(seen)
        seen[1] = latest
        changed = True
    for trade in data['trades']:
        if trade['from'] == me and trade['news']:
            trade['news'] = 0
            changed = True
    if changed:
        _store(data)


_COMMANDS = {'say': (_say, 2, 3), 'friend': (_friend, 1, 1), 'unfriend': (_unfriend, 1, 1),
             'offer': (_offer, 3, 4), 'accept': (_accept, 1, 1), 'decline': (_decline, 1, 1),
             'withdraw': (_withdraw, 1, 1), 'read': (_read, 0, 0)}


def command(parts):
    """'' on success, otherwise a message for the player."""
    try:
        verb = parts and parts[0] or ''
        reason = wardrobe.busy()
        if reason:
            raise _Refused(reason)
        if verb == 'reset' and len(parts) == 1:
            _reset()
            return ''
        action, low, high = _COMMANDS.get(verb, (None, 0, 0))
        if not action or not low <= len(parts) - 1 <= high:
            raise _Refused('Unknown social request.')
        me = _me()
        action(_load(), me, *parts[1:])
        return ''
    except _Refused:
        return str(sys.exc_info()[1])
    except (IOError, ValueError, RuntimeError):
        # The host or the save validator refused a write; both files are
        # replaced whole, so an unfinished trade is resolved by _settle.
        return 'Could not update the local save: %s' % sys.exc_info()[1]


def _reset():
    """Replace an unreadable log at the player's explicit request only."""
    try:
        _parse(skyhost.read_save('social.dat'))
    except ValueError:
        _store(_parse(''))
        return
    raise _Refused('The social log is readable and was kept.')


def _inbox(data, me):
    seen = _seen(data, me)[1]
    unread = len([m for m in data['mail'] if me in m['to'] and m['id'] > seen])
    offers = len([t for t in data['trades'] if t['to'] == me and t['state'] == 'open'])
    answers = len([t for t in data['trades'] if t['from'] == me and t['news']])
    return [_name(me), str(unread), str(offers), str(answers), '']


def _people(data, me):
    names = _pilots()
    friends = _friends(data, me)
    keys = [key for key in names if key != me]
    keys.extend([key for key in friends if key not in names])
    rows = [(key not in friends, _name(key).lower(), key) for key in keys]
    rows.sort()
    return [[key, _name(key), str(int(not stranger)), str(int(key in names))]
            for stranger, _, key in rows]


def _log(data, me):
    seen = _seen(data, me)[1]
    result = []
    for letter in data['mail']:
        mine = letter['from'] == me
        if not mine and me not in letter['to']:
            continue
        note = {YELL: '', FRIENDS: ' (to friends)'}.get(letter['how'], ' (to you)')
        if mine and letter['how'] == WHISPER:
            note = ' (to %s)' % _name(letter['to'][0])
        result.append([str(letter['id']), (mine and 'You' or _name(letter['from'])) + note,
                       _SPOKEN[tuple(letter['code'])], str(int(not mine and letter['id'] > seen))])
    return result


def _bag(key):
    inventory = _account(wardrobe.Ledger(), _pilots(), key).inventory
    return [[str(slot)] + wardrobe.describe(inventory[slot])
            for slot in sorted(inventory) if slot >= 16]


def _trades(data, me):
    """Newest first. Each trade row is followed by its items, seen from this side."""
    names = _pilots()
    ledger = wardrobe.Ledger()
    result = []
    for trade in data['trades'][::-1]:
        if me not in (trade['from'], trade['to']):
            continue
        mine = trade['from'] == me
        other = trade[mine and 'to' or 'from']
        stale = ''
        if trade['state'] == 'open':
            if other not in names:
                stale = '%s is no longer saved on this computer.' % _name(other)
            elif not (_holds(ledger.account(names[trade['from']]), trade['give'])
                      and _holds(ledger.account(names[trade['to']]), trade['get'])):
                stale = 'Some of these items are no longer in the bag.'
        result.append(['trade', str(trade['id']), mine and 'out' or 'in', other, _name(other),
                       trade['state'], str(int(mine and trade['news'])), stale])
        for side, items in (('give', trade[mine and 'give' or 'get']),
                            ('get', trade[mine and 'get' or 'give'])):
            for slot, packed in items:
                result.append(['item', side, str(slot)] + wardrobe.describe(wardrobe.unpack(packed)))
    return result


def query(parts):
    if parts == ['phrases']:
        return [['.'.join([str(i) for i in path]), label, str(int(leaf))]
                for path, label, leaf in _TREE]
    try:
        me = _me()
        if len(parts) in (1, 2) and parts[0] == 'items':
            return _bag(parts[-1] == 'items' and me or parts[1])
        data = _load()
    except _Refused:
        # The summary carries the reason; dependent lists are simply empty.
        if not parts:
            return [['', '0', '0', '0', str(sys.exc_info()[1])]]
        return []
    if not parts:
        return [_inbox(data, me)]
    views = {'pilots': _people, 'log': _log, 'trades': _trades}
    if len(parts) != 1 or parts[0] not in views:
        raise ValueError('unknown social query')
    return views[parts[0]](data, me)
