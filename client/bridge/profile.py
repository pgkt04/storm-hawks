"""Private offline profile and diagnostic streams for the embedded Python 2.5 client."""

import sys

_LIMIT = 262144
_GOLD_MAX = 4294967295
# On the target 32-bit interpreter this includes long as well as int.
_INTEGER_TYPES = (int, type(_GOLD_MAX))
_HEX = '0123456789abcdefABCDEF'
_ESCAPES = {'\\': '\\', "'": "'", '"': '"', 'n': '\n', 'r': '\r', 't': '\t',
            'a': '\a', 'b': '\b', 'f': '\f', 'v': '\v'}


class _Literal(object):
    """The repr subset used by the client, not a Python expression evaluator."""

    def __init__(self, text):
        if type(text) is not str or len(text) > _LIMIT:
            raise ValueError('expected a bounded byte string')
        self.text = text
        self.pos = 0

    def peek(self):
        while self.pos < len(self.text):
            c = self.text[self.pos]
            if c not in ' \t\r\n':
                return c
            self.pos += 1
        return None

    def take(self, token):
        if self.peek() != token:
            return False
        self.pos += 1
        return True

    def string(self):
        wide = self.take('u')
        s = self.text
        if self.pos == len(s) or s[self.pos] not in "'\"":
            raise ValueError('expected quoted string')
        quote = s[self.pos]
        self.pos += 1
        result = []
        while self.pos < len(s):
            c = s[self.pos]
            self.pos += 1
            if c == quote:
                return (u'' if wide else '').join(result)
            if not ' ' <= c <= '~' or len(result) >= 64:
                raise ValueError('invalid profile string')
            if c == '\\':
                if self.pos == len(s):
                    break
                code = s[self.pos]
                self.pos += 1
                if code in _ESCAPES:
                    c = _ESCAPES[code]
                else:
                    width = {'x': 2, 'u': 4, 'U': 8}.get(code)
                    if not width or (not wide and code != 'x'):
                        raise ValueError('unsupported string escape')
                    digits = s[self.pos:self.pos + width]
                    if len(digits) != width or not all(d in _HEX for d in digits):
                        raise ValueError('invalid string escape')
                    self.pos += width
                    value = int(digits, 16)
                    if value > sys.maxunicode or 0xd800 <= value <= 0xdfff:
                        raise ValueError('invalid Unicode character')
                    c = u'%c' % value if wide else chr(value)
            result.append(c)
        raise ValueError('unterminated string')

    def integer(self):
        s = self.text
        negative = self.take('-')
        # CharCreationColours also passes isolated 0xHH literals to this hook.
        base = 10
        if s[self.pos:self.pos + 2] in ('0x', '0X'):
            self.pos += 2
            base = 16
        start = self.pos
        digits = _HEX if base == 16 else '0123456789'
        while self.pos < len(s) and s[self.pos] in digits:
            self.pos += 1
        size = self.pos - start
        if not 1 <= size <= 20 or (base == 10 and size > 1 and s[start] == '0'):
            raise ValueError('expected integer literal')
        n = int(s[start:self.pos], base)
        if self.pos < len(s) and s[self.pos] in 'lL':
            self.pos += 1
        return -n if negative else n

    def value(self, depth=0):
        if depth > 8:
            raise ValueError('profile nesting too deep')
        c = self.peek()
        if c in ("'", '"', 'u'):
            return self.string()
        if c not in ('{', '['):
            return self.integer()
        self.pos += 1
        mapping = c == '{'
        result = {} if mapping else []
        end = '}' if mapping else ']'
        while not self.take(end):
            if mapping:
                key = self.string()
                if key in result or len(result) >= 32 or not self.take(':'):
                    raise ValueError('invalid or duplicate profile field')
                result[key] = self.value(depth + 1)
            else:
                result.append(self.value(depth + 1))
            if self.take(end):
                break
            if not self.take(','):
                raise ValueError('missing literal separator')
        return result


def literal(text, *args, **kwargs):
    # Recovered callers pass optional globals/locals; neither is consulted.
    parser = _Literal(text)
    value = parser.value()
    if parser.peek() is not None:
        raise ValueError('trailing input after literal')
    return value


_STYLE = {'class': 5, 'species': 2, 'hair': 2, 'gender': 1, 'clothes': 2}
_COLOURS = ('eyeColour', 'hairColour1', 'hairColour2', 'clothesColour1',
            'clothesColour2', 'skinColour')
_APPEARANCE = ('name',) + tuple(_STYLE) + _COLOURS
_OFFLINE = ('gold', 'inventory_equipped', 'inventory_bag')


def _number(fields, key, low, high):
    n = fields.get(key)
    if type(n) not in _INTEGER_TYPES or not low <= n <= high:
        raise ValueError('invalid profile field: ' + key)
    return n


def _fields(record, allowed):
    if type(record) is not dict or not all(k in allowed for k in record):
        raise ValueError('invalid profile record fields')


def _inventory(items, first, last):
    if type(items) is not list:
        raise ValueError('expected serialized inventory list')
    nodes = set()
    for item in items:
        if type(item) is not dict or len(item) != 6:
            raise ValueError('invalid inventory entry')
        slot = _number(item, 'inventoryLocation', first, last)
        socket = _number(item, 'socketCode', 1, 255)
        # The shipped ITEM_MAP contains precisely prototypes 1 through 100.
        _number(item, 'prototype_id', 1, 100)
        _number(item, 'colour1', 0, 255)
        _number(item, 'colour2', 0, 255)
        _number(item, 'condition', 0, 65535)
        if (slot, socket) in nodes:
            raise ValueError('duplicate inventory socket')
        nodes.add((slot, socket))
    for slot, socket in nodes:
        if socket > 1:
            # InventoryItem.insert descends low bit first; the parent drops
            # the last branch bit, immediately below the leading sentinel.
            bit = 1
            while bit * 2 <= socket:
                bit *= 2
            parent = (socket - bit) | (bit >> 1)
            if (slot, parent) not in nodes:
                raise ValueError('missing inventory parent')


def _validate(record):
    _fields(record, _APPEARANCE + ('data', 'offline'))
    name = record.get('name')
    if (type(name) not in (str, type(u'')) or not name.strip() or len(name) > 15
            or any(ord(c) < 32 or ord(c) == 127 for c in name)):
        raise ValueError('invalid character name')
    data = record.get('data', {})
    _fields(data, _APPEARANCE)
    if data.get('name', name) != name:
        raise ValueError('inconsistent character name')
    for source in (data, record):
        for key in source:
            if key in _STYLE or key in _COLOURS:
                _number(source, key, 0, _STYLE.get(key, 255))
    offline = record.get('offline', {})
    _fields(offline, _OFFLINE)
    if 'gold' in offline:
        _number(offline, 'gold', 0, _GOLD_MAX)
    if 'inventory_equipped' in offline:
        _inventory(offline['inventory_equipped'], 0, 15)
    if 'inventory_bag' in offline:
        _inventory(offline['inventory_bag'], 16, 255)


def _scan(text, characters=None):
    if type(text) is not str or len(text) > _LIMIT:
        raise ValueError('invalid player.dat size or encoding')
    names = set()
    for line in text.split('\n'):
        # readlines() and iteration must agree on where each record ends.
        cr = line.find('\r')
        if cr != -1 and cr != len(line) - 1:
            raise ValueError('invalid player.dat line ending')
        if not line.strip(' \t\r'):
            continue
        record = literal(line)
        _validate(record)
        if record['name'] in names:
            raise ValueError('duplicate character name')
        names.add(record['name'])
        if characters is not None:
            # Match CharSelection and RaceInfo: outer fields override sliders,
            # while the original nested data and offline block stay intact.
            flat = dict(record.get('data', {}))
            flat.update(record)
            for key in _STYLE:
                flat.setdefault(key, 0)
            for key in _COLOURS:
                flat.setdefault(key, 128)
            characters.append(flat)
    return len(names)


def _characters(text):
    result = []
    _scan(text, result)
    return result


def characters():
    import skyhost
    return _characters(skyhost.read_save('player.dat'))


class _Reader(object):
    def __init__(self, data):
        self.data = data
        self.pos = 0

    def close(self):
        self.data = None

    def read(self, size=-1):
        if self.data is None:
            raise ValueError('read from closed stream')
        start = self.pos
        self.pos = len(self.data) if size < 0 else min(start + size, len(self.data))
        return self.data[start:self.pos]

    def readline(self):
        if self.data is None:
            raise ValueError('read from closed stream')
        end = self.data.find('\n', self.pos)
        return self.read(-1 if end < 0 else end + 1 - self.pos)

    def readlines(self):
        return self.read().splitlines(True)

    def __iter__(self):
        return self

    def next(self):
        line = self.readline()
        if not line:
            raise StopIteration
        return line


class _Save(object):
    """Stage a complete rewrite. A dropped handle must never truncate a save."""

    def __init__(self, previous, append):
        self.previous = previous
        self.parts = []
        self.size = 0
        if append and previous:
            self.write(previous)
            if not previous.endswith('\n'):
                self.write('\n')

    def write(self, text):
        if self.parts is None:
            raise ValueError('write to closed stream')
        if type(text) is not str or self.size + len(text) > _LIMIT:
            self.parts = None
            raise ValueError('invalid player.dat write')
        if text:
            self.parts.append(text)
            self.size += len(text)

    def close(self):
        if self.parts is None:
            return
        payload = ''.join(self.parts)
        self.parts = None
        if not _scan(payload):
            raise ValueError('refusing empty player.dat replacement')
        import skyhost
        if skyhost.read_save('player.dat') != self.previous:
            raise IOError('player.dat changed during save')
        skyhost.write_save('player.dat', payload)


class _Log(object):
    encoding = 'utf-8'
    softspace = 0

    def __init__(self, prefix):
        self.prefix = prefix
        self.pending = ''

    def write(self, text):
        if self.pending is None:
            raise ValueError('write to closed log')
        if type(text) is not str:
            text = text.encode(self.encoding)
        self.pending += text.replace('\0', '\\x00')
        if '\n' in text or len(self.pending) >= 4096:
            self.flush()

    def flush(self):
        if self.pending is None:
            raise ValueError('flush of closed log')
        if self.pending:
            import skyhost
            skyhost.log(self.prefix + self.pending)
            self.pending = ''

    def close(self):
        if self.pending is not None:
            self.flush()
            self.pending = None


def open(filename, mode='r'):
    if type(filename) is not str or type(mode) is not str:
        raise IOError('expected a private stream name and mode')
    if filename == 'python.log' and mode in ('w', 'a'):
        return _Log('')
    if filename == 'NetInfo.txt' and mode == 'a':
        return _Log('[NetInfo] ')
    if filename == 'offline.txt' and mode == 'r':
        import skyhost
        text = skyhost.read_save('offline.txt')
        if text not in ('saharr_test_2', 'cave_track'):
            raise ValueError('invalid offline space')
        return _Reader(text)
    if filename == 'player.dat' and mode in ('r', 'w', 'a'):
        import skyhost
        data = skyhost.read_save('player.dat')
        # Several legacy readers skip bad rows. Reject the entire source
        # before they can accidentally rewrite only the readable subset.
        _scan(data)
        if mode == 'r':
            return _Reader(data.replace('\r\n', '\n'))
        return _Save(data, mode == 'a')
    raise IOError('private stream or access mode not permitted')
