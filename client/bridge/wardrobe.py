"""Inventory, outfit and shop transactions for the saved pilots (Python 2.5).

Serialized items are the client's own six-field nodes. player.dat is written
first; the live avatar only ever takes over what has been committed.
"""
import sys
import _random
import profile
import racing
from InventoryItem import (InventoryItem, WEAR_SLOT_COUNT, TOTAL_SLOT_COUNT,
                           deserialize, serialize, swapInventorySlots)
from items import ITEM_MAP, CLOTHES_DESC

WORN = 0
REACH = 10.0            # PlayerAvatar.enterWorld: target.maxDistance
SHELF = 15              # layers/shop.py has a 3 x 5 grid
PURSE = 2147483647      # the native frame carries gold as a 32-bit integer
PIECES = ('gloves', 'shirt', 'pants', 'shoes')
SIDES = {'L': 'left ', 'R': 'right '}
_shelf = None


class Refused(Exception):
    """A user-facing reason to leave everything as it was."""


class Random(_random.Random):
    """The part of the 2.5 random module used by ShopMode, same sequence."""

    def __init__(self, seed):
        self.seed(seed)

    def choice(self, options):
        return options[int(self.random()*len(options))]

    def sample(self, population, k):
        # Random.sample takes this branch for up to 85 choices of 15. A
        # vendor's two outfit styles never offer more than that.
        pool = list(population)
        n = len(pool)
        if not k <= n <= 85:
            raise ValueError('unsupported sample size')
        result = []
        for i in range(k):
            j = int(self.random()*(n-i))
            result.append(pool[j])
            pool[j] = pool[n-i-1]
        return result


def translate(value, which):
    """CharacterModel.translateColour: palette position to an RGBA fraction."""
    import Bitcasters.CharCreationColours
    stops = getattr(Bitcasters.CharCreationColours, which)
    value = value/256.0*(len(stops)-1)
    k = int(value)
    return tuple([(a+(b-a)*(value-k))/255 for a, b in zip(stops[k]+(1,), stops[k+1]+(1,))])


def _shop():
    if 'random' not in sys.modules:
        from __main__ import space
        space('random', Random=Random)
        # ShopMode logs the exact shade of each item through this name.
        sys.modules['Bitcasters.CharacterModel'].translateColour = translate
    import Bitcasters.mode.ShopMode
    return Bitcasters.mode.ShopMode


class Account(object):
    def __init__(self, record):
        saved = record.get('offline', {})
        self.gold = saved.get('gold', 0)
        self.inventory = deserialize(saved.get('inventory_equipped', []))
        self.inventory.update(deserialize(saved.get('inventory_bag', [])))

    def worn(self):
        return serialize(dict([(k, v) for k, v in self.inventory.items() if k < WEAR_SLOT_COUNT]))

    def bag(self):
        return serialize(dict([(k, v) for k, v in self.inventory.items() if k >= WEAR_SLOT_COUNT]))


class Ledger(object):
    """One read-modify-write of player.dat across any number of pilots."""

    def __init__(self):
        # The stream remembers what was on disk and refuses to overwrite
        # anything newer. Dropping it unused leaves the save alone.
        self.stream = profile.open('player.dat', 'w')
        self.records = [profile.literal(line) for line in self.stream.previous.splitlines()
                        if line.strip()]
        self.accounts = {}

    def account(self, name):
        if name not in self.accounts:
            for record in self.records:
                if record['name'] == name:
                    self.accounts[name] = Account(record)
                    break
            else:
                raise KeyError(name)
        return self.accounts[name]

    def save(self):
        for record in self.records:
            account = self.accounts.get(record['name'])
            if account:
                record.setdefault('offline', {}).update(gold=account.gold,
                    inventory_equipped=account.worn(), inventory_bag=account.bag())
        for record in self.records:
            self.stream.write(repr(record)+'\n')
        self.stream.close()

    def sync(self):
        """Give the pilot in the world exactly what was saved."""
        import compat
        player = compat.state.player
        account = player and self.accounts.get(player.name)
        if not account:
            return
        player.gold = account.gold
        player.inventory = account.inventory
        worn = WORN in account.inventory and serialize({WORN: account.inventory[WORN]}) or []
        if worn != player.equipped:
            player.equipped = worn
            player.refreshEquipment()

    def commit(self):
        self.save()
        self.sync()


def free_slot(inventory):
    for slot in range(WEAR_SLOT_COUNT, TOTAL_SLOT_COUNT):
        if slot not in inventory:
            return slot
    return None


def pack(item):
    """Location-free description of an item and its sockets, for other saves."""
    return item.serialize(0, 1)


def unpack(description):
    profile._inventory(description, 0, 0)
    if not description:
        raise ValueError('expected an item')
    return deserialize(description)[0]


def overlay(look, equipped):
    """Dress a flat appearance dict in a serialized equipped list."""
    look['item'] = 0
    for node in equipped:
        if node['inventoryLocation'] == WORN and node['socketCode'] == 1:
            look.update(item=node['prototype_id'], clothesColour1=node['colour1'],
                        clothesColour2=node['colour2'],
                        clothes=ITEM_MAP[node['prototype_id']]['clothes_setting'])
    return look


def busy():
    import compat
    player = compat.state.player
    if player is None:
        return 'Choose a pilot first.'
    event = racing.info()
    if event['gates']:
        return 'Finish the race first.'
    if event.get('custom'):
        return 'Leave the map kit first.'
    if player.transforming:
        return 'Wait for your skyride to finish transforming.'
    return ''


def _near(player, entity):
    return (player.position-entity.position).length()


def vendor(kind=-1):
    """The nearest shopkeeper of a kind (-1 any) the pilot can deal with."""
    import compat
    player = compat.state.player
    # User.setVehicle turns targeting off for as long as a pilot is mounted.
    if busy() or player.mountType:
        return None
    near = [(_near(player, e), e.id, e) for e in compat.state.entities.values()
            if e.spaceID == player.spaceID and hasattr(e, 'vendorType')
            and kind in (-1, e.vendorType)]
    if near and min(near)[0] <= REACH:
        return min(near)[2]
    return None


def _dealer(key):
    import compat
    player = compat.state.player
    npc = compat.state.entities.get(key)
    if npc is None or not hasattr(npc, 'vendorType') or npc.spaceID != player.spaceID:
        raise Refused('That shopkeeper is not here.')
    if player.mountType:
        raise Refused('Get off your skyride to shop.')
    if _near(player, npc) > REACH:
        raise Refused('Move closer to %s.' % npc.name_for_shop_gui())
    return npc


def _stock(npc):
    global _shelf
    if _shelf is None or _shelf[0] != npc.id:
        goods = _shop().build_stock_from_items_map(SHELF, vendor_type=npc.vendorType, seed=npc.id)
        if not goods:
            raise RuntimeError('ShopMode built no stock')
        _shelf = npc.id, goods
    return _shelf[1]


def _hex(rgb):
    return '%02x%02x%02x' % tuple(rgb)


def _shades(colours):
    return [_hex([int(x*255+.5) for x in translate(colour, which)[:3]])
            for colour, which in zip(colours, ('clothesColour1', 'clothesColour2'))]


def _trim(raw):
    lines = []
    for piece in PIECES:
        zones = []
        for zone, metal in sorted(raw.get(piece, {}).items()):
            part = zone.split('_')
            zones.append('%s%s %s' % (SIDES.get(part[-1], ''), part[0].replace('upperarm', 'upper arm'), metal))
        if zones:
            lines.append('%s: %s' % (piece.capitalize(), ', '.join(zones)))
    return '. '.join(lines) or 'No metal trim'


def _card(prototype, colours):
    raw = ITEM_MAP[prototype]
    shop = _shop()
    title, text = CLOTHES_DESC[raw['clothes_setting']].split('\n', 1)
    metal = shop.MATERIAL_COLOURS.get(shop._dominant_material(raw))
    return ([str(prototype), title, text, _trim(raw), str(raw['cost']), str(raw['cost']//2),
             str(raw['clothes_setting'])] + _shades(colours) + [metal and _hex(metal) or ''])


def describe(item):
    """Display columns: prototype, title, text, trim, cost, sale value, style,
    bright, dark and metal colours as RRGGBB (metal may be empty)."""
    return _card(item.prototype, item.colours)


def query(parts):
    import compat
    player = compat.state.player
    if player is None:
        return [['busy', busy()]]
    inventory = player.inventory
    name = ''.join([' ' <= c <= '~' and str(c) or '?' for c in player.name])
    rows = [['pilot', name, str(player.gold), str(TOTAL_SLOT_COUNT-WEAR_SLOT_COUNT)]]
    style = getattr(player, '_saved_clothes', 0)
    rows.append(['base', str(style)] + _shades((player.clothesColour1, player.clothesColour2)))
    for slot in sorted(inventory):
        rows.append(['item', str(slot)] + describe(inventory[slot]))
    if busy():
        rows.append(['busy', busy()])
    elif parts[:1] == ['shop']:
        npc = vendor(int(parts[1]))
        if npc is not None:
            rows.append(['vendor', str(npc.id), str(npc.vendorType), npc.name_for_shop_gui()])
            for index, item in sorted(_stock(npc).items()):
                rows.append(['stock', str(index)] + _card(item.id, item.colours))
    return rows


def _item(account, slot):
    if slot < WEAR_SLOT_COUNT or slot not in account.inventory:
        raise Refused('That item is no longer in your bag.')
    return account.inventory[slot]


def _room(account):
    slot = free_slot(account.inventory)
    if slot is None:
        raise Refused('Your bag is full.')
    return slot


def _equip(account, slot):
    _item(account, slot)
    # Whatever was worn takes over the emptied bag slot.
    swapInventorySlots(account.inventory, slot, WORN)


def _unequip(account):
    if WORN not in account.inventory:
        raise Refused('You are already wearing your own clothes.')
    swapInventorySlots(account.inventory, WORN, _room(account))


def _buy(account, npc, index, prototype):
    # Names the item too: a panel may outlive the stock it was drawn from.
    item = _stock(_dealer(npc)).get(index)
    if item is None or item.id != prototype:
        raise Refused('The shopkeeper no longer has that item.')
    if account.gold < item.cost():
        raise Refused('That costs %d gold and you only have %d gold.' % (item.cost(), account.gold))
    slot = _room(account)
    bought = InventoryItem()
    bought.insert({'prototype_id': item.id, 'colour1': item.colours[0],
                   'colour2': item.colours[1], 'condition': 0}, 1)
    account.inventory[slot] = bought
    account.gold -= item.cost()


def _sell(account, npc, slot):
    _dealer(npc)
    value = _item(account, slot).cost()//2
    if account.gold+value > PURSE:
        raise Refused('Your purse cannot hold any more gold.')
    del account.inventory[slot]
    account.gold += value


_VERBS = {'equip': (_equip, 1), 'unequip': (_unequip, 0), 'buy': (_buy, 3), 'sell': (_sell, 2)}


def command(parts):
    import compat
    action, count = _VERBS[parts[0]]
    numbers = [int(x) for x in parts[1:]]
    if len(numbers) != count:
        raise ValueError('wrong number of wardrobe arguments')
    reason = busy()
    if reason:
        return reason
    try:
        ledger = Ledger()
        action(ledger.account(compat.state.player.name), *numbers)
        ledger.save()
    except Refused:
        return str(sys.exc_info()[1])
    except (IOError, KeyError, ValueError, RuntimeError):
        import traceback
        traceback.print_exc()
        return 'That did not go through. Nothing was changed.'
    ledger.sync()
    return ''
