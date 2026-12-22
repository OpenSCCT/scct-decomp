"""Rebuild the jump that the linker writes for a call to a function of another DLL.

A source that calls an imported function without __declspec(dllimport) makes the linker add
jmp dword ptr [import slot], six bytes that no compiler wrote. A unit asks for this module with

    "import_thunk": {"definitions": ["src/x.def", ...], "module": "MSVCR70.dll", "import": "free"}

where "import" is the imported name, or the ordinal of an import by ordinal, and "rebuilt_symbol" is
the function's name in the object. "stubs", when present, lists externals of the source that neither
the object nor an import library defines; each becomes one int3, as in link_image.py. The unit's artifact is a real link: LINK.EXE beside the compiler
makes an import library from each committed module-definition file, as the DLL's own build did, and
links the source's object against them.

At build time (link_import_thunk) the object must refer to the function as an undefined external and
must not name its import slot, so the compiler cannot have written the jump. In the linked image
(place_import_thunk) exactly one jump must go through the slot of the recorded import. The address in
the result comes from retail's import directory: the one slot that retail binds to the same module and
the same name or ordinal. The retail code bytes are never an input.
"""
import re
import struct

from images import file_pe_data, pe_file_sections
from link_image import stub_object
from link_x86 import region, symbol_index

SIZE = 6
OPTIONS = ("/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/OPT:NOREF", "/BASE:0x10000000")
# Data and markers of the C runtime's static part, which the compiler refers to by itself for floating
# point, exception frames and type descriptors. The link needs them defined; nothing reads what they hold.
RUNTIME_MARKERS = (b"__fltused", b"__except_list", b"??_7type_info@@6B@")
IMPORT_LIMIT = 0x4000


def decorated(entry):
    """The object symbol for which a module-definition entry makes an import."""
    return entry if entry.startswith("?") else "_" + entry


def is_undecorated_stdcall(symbol, entry):
    """True for _Name@N when the DLL exports a plain Name, as system DLLs do."""
    return re.fullmatch(r"_" + re.escape(entry) + r"@\d+", symbol) is not None


def check_import_thunk(unit):
    """Validate the record, and return (definitions, module, import, symbol, stubs)."""
    spec, symbol = unit["import_thunk"], unit.get("rebuilt_symbol")
    other = {key for key in unit if key.startswith(("coff_", "ltcg_")) or key in ("rebuilt_offset", "rebuilt_storage_class")}
    if (other or not isinstance(symbol, str) or not symbol or unit["size"] != SIZE
            or not isinstance(spec, dict) or set(spec) - {"stubs"} != {"definitions", "module", "import"}):
        raise ValueError("an import thunk is six bytes and needs its definitions, module and import alone")
    files, module, name = spec["definitions"], spec["module"], spec["import"]
    if (not isinstance(files, list) or not files or len(set(map(str, files))) != len(files)
            or not all(isinstance(f, str) and f.endswith(".def") and f in unit["inputs"] for f in files)):
        raise ValueError("an import thunk's module-definition files must be inputs of the unit")
    if not isinstance(module, str) or not re.fullmatch(r"[A-Za-z0-9_]+\.dll", module):
        raise ValueError("name the DLL that an import thunk leads to")
    if type(name) is int:
        if not 0 < name <= 0xffff:
            raise ValueError("invalid import ordinal")
    elif (not isinstance(name, str) or not re.fullmatch(r"[!-~]+", name)
          or symbol != decorated(name) and not is_undecorated_stdcall(symbol, name)):
        raise ValueError("the imported name is not the one the object's symbol stands for")
    stubs = spec.get("stubs", [])
    if (not isinstance(stubs, list) or not all(isinstance(s, str) and s for s in stubs) or len(set(stubs)) != len(stubs)
            or symbol in stubs or any(s.startswith("__imp_") for s in stubs)):
        raise ValueError("stubs are distinct externals other than imports")
    bindings = unit.get("link_bindings")
    if (not isinstance(bindings, dict) or set(bindings) != {"__imp_" + symbol}
            or not str(bindings["__imp_" + symbol].get("basis", "")).strip()):
        raise ValueError("an import thunk binds its import slot, and nothing else")
    return files, module, name, symbol, stubs


def parse_definition(text):
    """Return (module, {entry: ordinal or None}) for the module-definition subset that units use."""
    lines = [line.split(";")[0].split() for line in text.splitlines()]
    lines = [line for line in lines if line]
    if len(lines) < 3 or len(lines[0]) != 2 or lines[0][0] != "LIBRARY" or lines[1] != ["EXPORTS"]:
        raise ValueError("a module-definition file holds LIBRARY <dll>, EXPORTS and its entries")
    entries = {}
    for words in lines[2:]:
        name, rest = words[0], words[1:]
        ordinal = None
        if rest:
            if len(rest) != 2 or rest[1] != "NONAME" or not re.fullmatch(r"@[1-9]\d{0,4}", rest[0]):
                raise ValueError("a module-definition entry is a name, or a name with @ordinal NONAME")
            ordinal = int(rest[0][1:])
        if "=" in name or name in entries or ordinal is not None and ordinal in entries.values():
            raise ValueError(f"invalid or repeated module-definition entry {name}")
        entries[name] = ordinal
    return lines[0][1], entries


def undefined_externals(obj):
    """The object's undefined external symbols, and those of them that a relocation refers to."""
    sections, symbols, _, _, _ = symbol_index(bytes(obj))
    undefined = {i: name for i, (name, value, section, _, storage) in symbols.items()
                 if not section and not value and storage == 2}
    used = set()
    for k in range(sections):
        relocs, = struct.unpack_from("<I", obj, 20 + 40 * k + 24)
        count, _, flags = struct.unpack_from("<HHI", obj, 20 + 40 * k + 32)
        if flags & 0x01000000:
            raise ValueError("extended relocations beside an import thunk")
        for _, index, kind in struct.iter_unpack("<IIH", region(obj, relocs, count * 10)):
            if index in undefined and kind in (6, 0x14):
                used.add(undefined[index])
    return set(undefined.values()), used


def check_reference(obj, symbol):
    """Require that the object calls the function as an ordinary external."""
    undefined, used = undefined_externals(obj)
    if any(name == b"__imp_" + symbol.encode("ascii") for name, *_ in symbol_index(bytes(obj))[1].values()):
        raise ValueError(f"the source declares {symbol} dllimport, so the compiler reaches its slot itself")
    if symbol.encode("ascii") not in used:
        raise ValueError(f"the source does not refer to {symbol} as an external function")
    return undefined


def link_import_thunk(unit, obj, linker, folder, run):
    """Link the unit's object against its import libraries. run(command) runs one tool."""
    files, module, name, symbol, stubs = check_import_thunk(unit)
    undefined = check_reference(obj.read_bytes(), symbol)
    if any(s.encode("ascii") not in undefined for s in stubs):
        raise ValueError("a stub is no external of the source")
    libraries, found, taken = [], [], set(stubs)
    for k, path in enumerate(files):
        dll, entries = parse_definition((folder / path).read_text(encoding="ascii"))
        shapes, plain = [], False
        for entry, ordinal in entries.items():
            symbols = [decorated(entry)]
            if ordinal is None:
                stdcall = [s for s in map(bytes.decode, undefined) if is_undecorated_stdcall(s, entry)]
                if len(stdcall) > 1:
                    raise ValueError(f"the object calls {entry} with two argument sizes")
                plain = plain or bool(stdcall)
                symbols = stdcall or symbols
            if symbols[0] in taken:
                raise ValueError(f"two import libraries or stubs define {symbols[0]}")
            taken.add(symbols[0])
            shapes += symbols
            if symbols[0] == symbol:
                found.append((dll, entry if ordinal is None else ordinal))
        library = obj.with_name(f"{obj.stem}_import{k}.lib")
        command = [str(linker), "/LIB", "/nologo", "/MACHINE:X86", "/DEF:" + str(folder / path), "/OUT:" + str(library)]
        if plain:
            # Given an object that defines the functions, the librarian imports _Name@N under the plain Name.
            shape = obj.with_name(f"{obj.stem}_import{k}.obj")
            shape.write_bytes(stub_object(shapes))
            command.append(str(shape))
        run(command)
        libraries.append(str(library))
    if found != [(module, name)]:
        raise ValueError(f"the module-definition files do not import {name} from {module} as {symbol}")
    dll = obj.with_suffix(".dll")
    command = [str(linker), *OPTIONS, "/OUT:" + str(dll), str(obj), *libraries]
    names = [*stubs, *(m.decode() for m in RUNTIME_MARKERS if m in undefined and m.decode() not in stubs)]
    if names:
        extra = obj.with_name(obj.stem + "_stubs.obj")
        extra.write_bytes(stub_object(names))
        command.append(str(extra))
    run(command)
    return dll


def import_slots(image):
    """{(module in lower case, name or ordinal): [slot addresses]} from a PE image's import directory."""
    header, = struct.unpack_from("<I", image, 60)
    base, = struct.unpack_from("<I", image, header + 24 + 28)
    directory, size = struct.unpack_from("<II", image, header + 24 + 104)
    if not directory or size < 40:
        raise ValueError("the image has no import directory")

    def text(rva):
        data = b""
        while b"\0" not in data:
            data += file_pe_data(image, base + rva + len(data), 1)
            if len(data) > 4096:
                raise ValueError("unterminated import name")
        return data[:-1].decode("ascii")

    slots = {}
    for k in range(IMPORT_LIMIT):
        names, _, _, module, table = struct.unpack("<5I", file_pe_data(image, base + directory + 20 * k, 20))
        if not module:
            return slots
        for n in range(IMPORT_LIMIT):
            value, = struct.unpack("<I", file_pe_data(image, base + (names or table) + 4 * n, 4))
            if not value:
                break
            key = text(module).lower(), value & 0xffff if value >> 31 else text(value + 2)
            slots.setdefault(key, []).append(base + table + 4 * n)
        else:
            raise ValueError("unterminated import name table")
    raise ValueError("unterminated import directory")


def one_slot(image, module, name, what):
    found = import_slots(image).get((module.lower(), name), [])
    if len(found) != 1:
        raise ValueError(f"{what} binds {name} of {module} to {len(found)} import slots")
    return found[0]


def place_import_thunk(image, unit, original):
    """Return the thunk's six bytes with the slot that retail's import directory gives the import."""
    _, module, name, symbol, _ = check_import_thunk(unit)
    if original is None:
        raise ValueError("an import thunk needs the retail image")
    jump = b"\xff\x25" + struct.pack("<I", one_slot(image, module, name, "the linked image"))
    count = sum(image[offset:offset + size].count(jump) for _, offset, size, _, flags in pe_file_sections(image)
                if flags & 0x20000000)
    if count != 1:
        raise ValueError(f"the linked image holds {count} import thunks for {symbol}")
    slot = one_slot(original, module, name, "retail")
    if unit["link_bindings"]["__imp_" + symbol]["va"] != slot:
        raise ValueError(f"the recorded slot of {symbol} differs from retail's import directory")
    return jump[:2] + struct.pack("<I", slot)
