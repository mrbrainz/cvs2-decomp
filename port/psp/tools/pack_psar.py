#!/usr/bin/env python3
"""Build minimal ISO9660 disc images and attach them to EBOOT.PBP DATA.PSAR."""
import argparse
import pathlib
import struct
import sys

SECTOR = 2048
PBP_MAGIC = b'\x00PBP'


def _both16(v):
    return struct.pack('<HH', v, ((v & 0xFF) << 8) | ((v >> 8) & 0xFF))


def _both32(v):
    return struct.pack('<II', v, int.from_bytes(struct.pack('<I', v), 'big'))


def _dir_record(name_bytes, lba, size, is_dir):
    nlen = len(name_bytes)
    rec_len = 33 + nlen + ((33 + nlen) & 1)
    rec = bytearray(rec_len)
    rec[0] = rec_len
    rec[2:10] = _both32(lba)
    rec[10:18] = _both32(size)
    rec[25] = 0x02 if is_dir else 0x00
    rec[26:30] = _both16(1)  # volume sequence number
    rec[32] = nlen
    rec[33:33 + nlen] = name_bytes
    return bytes(rec)


def _pack_dir_records(items):
    """Pack directory records into 2048-byte sectors without crossing sector boundaries."""
    out = bytearray()
    cur = bytearray(SECTOR)
    pos = 0
    for name_bytes, lba, size, is_dir in items:
        rec = _dir_record(name_bytes, lba, size, is_dir)
        if pos + len(rec) > SECTOR:
            out.extend(cur)
            cur = bytearray(SECTOR)
            pos = 0
        cur[pos:pos + len(rec)] = rec
        pos += len(rec)
    out.extend(cur)
    return bytes(out)


def build_iso_bytes(files, volume_id='CVS2_DISC'):
    """Build a minimal ISO9660 image from an iterable of (rel_path, bytes)."""
    root = {'dirs': {}, 'files': {}}
    for rel, data in files:
        parts = [p for p in rel.replace('\\', '/').strip('/').split('/') if p]
        if not parts:
            raise ValueError('empty file path')
        node = root
        for d in parts[:-1]:
            node = node['dirs'].setdefault(d, {'dirs': {}, 'files': {}})
        node['files'][parts[-1]] = bytes(data)

    # Collect directories in breadth-first order
    dirs = []

    def walk(node, parent):
        idx = len(dirs)
        dirs.append({'node': node, 'parent': parent if parent is not None else idx})
        for name in sorted(node['dirs']):
            walk(node['dirs'][name], idx)

    walk(root, None)

    # Pass 1: estimate directory sector counts (using placeholder LBAs; record size only depends on name length)
    next_lba = 18
    for d in dirs:
        items = [(b'\x00', 0, 0, True), (b'\x01', 0, 0, True)]
        for name in sorted(d['node']['dirs']):
            items.append((name.encode('ascii'), 0, 0, True))
        for name in sorted(d['node']['files']):
            iso_name = (name if ';' in name else f'{name};1').encode('ascii')
            items.append((iso_name, 0, 0, False))
        packed = _pack_dir_records(items)
        d['lba'] = next_lba
        d['size'] = len(packed)
        next_lba += len(packed) // SECTOR

    # Assign file LBAs
    file_extents = []
    for d in dirs:
        d['file_lbas'] = {}
        for name in sorted(d['node']['files']):
            data = d['node']['files'][name]
            nsectors = (len(data) + SECTOR - 1) // SECTOR
            d['file_lbas'][name] = next_lba
            file_extents.append((next_lba, data))
            next_lba += nsectors

    total_sectors = next_lba

    # Pass 2: build image
    img = bytearray(total_sectors * SECTOR)

    # Sector 16: Primary Volume Descriptor
    pvd = bytearray(SECTOR)
    pvd[0] = 0x01
    pvd[1:6] = b'CD001'
    pvd[6] = 0x01
    vol_b = volume_id.encode('ascii', 'replace')[:32].ljust(32, b' ')
    pvd[40:72] = vol_b
    pvd[80:88] = _both32(total_sectors)
    pvd[120:124] = _both16(1)
    pvd[124:128] = _both16(1)
    pvd[128:132] = _both16(SECTOR)
    root_rec = _dir_record(b'\x00', dirs[0]['lba'], dirs[0]['size'], True)
    pvd[156:156 + len(root_rec)] = root_rec
    img[16 * SECTOR:17 * SECTOR] = pvd

    # Sector 17: Volume Descriptor Set Terminator
    term = bytearray(SECTOR)
    term[0] = 0xFF
    term[1:6] = b'CD001'
    term[6] = 0x01
    img[17 * SECTOR:18 * SECTOR] = term

    # Directory extents
    dir_idx_by_node = {id(d['node']): i for i, d in enumerate(dirs)}
    for i, d in enumerate(dirs):
        p = dirs[d['parent']]
        items = [
            (b'\x00', d['lba'], d['size'], True),
            (b'\x01', p['lba'], p['size'], True),
        ]
        for name in sorted(d['node']['dirs']):
            child = dirs[dir_idx_by_node[id(d['node']['dirs'][name])]]
            items.append((name.encode('ascii'), child['lba'], child['size'], True))
        for name in sorted(d['node']['files']):
            data = d['node']['files'][name]
            iso_name = (name if ';' in name else f'{name};1').encode('ascii')
            items.append((iso_name, d['file_lbas'][name], len(data), False))
        packed = _pack_dir_records(items)
        assert len(packed) == d['size']
        off = d['lba'] * SECTOR
        img[off:off + len(packed)] = packed

    # File extents
    for lba, data in file_extents:
        off = lba * SECTOR
        img[off:off + len(data)] = data

    return bytes(img)


def build_iso_from_dir(src_dir, out_iso, volume_id='CVS2_DISC'):
    src = pathlib.Path(src_dir)
    if not src.is_dir():
        raise FileNotFoundError(f'Not a directory: {src}')
    files = []
    for p in sorted(src.rglob('*')):
        if p.is_file():
            files.append((p.relative_to(src).as_posix(), p.read_bytes()))
    iso = build_iso_bytes(files, volume_id=volume_id)
    pathlib.Path(out_iso).write_bytes(iso)
    return len(iso)


def inspect_pbp(eboot_path):
    data = pathlib.Path(eboot_path).read_bytes()
    if len(data) < 40 or data[:4] != PBP_MAGIC:
        raise ValueError(f'{eboot_path} is not a valid PBP file')
    hdr = struct.unpack_from('<10I', data, 0)
    psar_off = hdr[9]
    return {
        'version': hdr[1],
        'offsets': list(hdr[2:10]),
        'psar_offset': psar_off,
        'psar_size': max(0, len(data) - psar_off),
        'total_size': len(data),
    }


def attach_psar(eboot_in, iso_in, eboot_out):
    pbp = pathlib.Path(eboot_in).read_bytes()
    if len(pbp) < 40 or pbp[:4] != PBP_MAGIC:
        raise ValueError(f'{eboot_in} is not a valid PBP file')
    hdr = struct.unpack_from('<10I', pbp, 0)
    psar_off = hdr[9]
    if psar_off < 40 or psar_off > len(pbp) or hdr[8] > psar_off:
        raise ValueError(f'Invalid DATA.PSAR offset 0x{psar_off:x} in {eboot_in}')
    iso = pathlib.Path(iso_in).read_bytes()
    out = pbp[:psar_off] + iso
    pathlib.Path(eboot_out).write_bytes(out)
    return psar_off, len(iso)


def attach_psar_bytes(eboot_in, iso_bytes, eboot_out):
    pbp = pathlib.Path(eboot_in).read_bytes()
    if len(pbp) < 40 or pbp[:4] != PBP_MAGIC:
        raise ValueError(f'{eboot_in} is not a valid PBP file')
    hdr = struct.unpack_from('<10I', pbp, 0)
    psar_off = hdr[9]
    if psar_off < 40 or psar_off > len(pbp) or hdr[8] > psar_off:
        raise ValueError(f'Invalid DATA.PSAR offset 0x{psar_off:x} in {eboot_in}')
    pathlib.Path(eboot_out).write_bytes(pbp[:psar_off] + iso_bytes)
    return psar_off, len(iso_bytes)


def main(argv=None):
    ap = argparse.ArgumentParser(description='Build ISO9660 images and pack DATA.PSAR into EBOOT.PBP')
    sub = ap.add_subparsers(dest='cmd', required=True)

    p_mk = sub.add_parser('mkiso', help='Build minimal ISO9660 image from a directory')
    p_mk.add_argument('src_dir')
    p_mk.add_argument('out_iso')
    p_mk.add_argument('--volume-id', default='CVS2_DISC')

    p_att = sub.add_parser('attach', help='Attach an ISO9660 image into EBOOT.PBP DATA.PSAR')
    p_att.add_argument('eboot_in')
    p_att.add_argument('iso_in')
    p_att.add_argument('eboot_out')

    p_pk = sub.add_parser('pack', help='Build ISO9660 from directory and attach into EBOOT.PBP DATA.PSAR')
    p_pk.add_argument('eboot_in')
    p_pk.add_argument('src_dir')
    p_pk.add_argument('eboot_out')
    p_pk.add_argument('--volume-id', default='CVS2_DISC')

    p_info = sub.add_parser('info', help='Inspect EBOOT.PBP section offsets')
    p_info.add_argument('eboot_in')

    args = ap.parse_args(argv)
    if args.cmd == 'mkiso':
        sz = build_iso_from_dir(args.src_dir, args.out_iso, volume_id=args.volume_id)
        print(f'wrote {args.out_iso} ({sz} bytes)')
    elif args.cmd == 'attach':
        off, sz = attach_psar(args.eboot_in, args.iso_in, args.eboot_out)
        print(f'wrote {args.eboot_out} (DATA.PSAR at 0x{off:x}, {sz} bytes)')
    elif args.cmd == 'pack':
        src = pathlib.Path(args.src_dir)
        files = [(p.relative_to(src).as_posix(), p.read_bytes()) for p in sorted(src.rglob('*')) if p.is_file()]
        iso = build_iso_bytes(files, volume_id=args.volume_id)
        off, sz = attach_psar_bytes(args.eboot_in, iso, args.eboot_out)
        print(f'wrote {args.eboot_out} (DATA.PSAR at 0x{off:x}, {sz} bytes)')
    elif args.cmd == 'info':
        info = inspect_pbp(args.eboot_in)
        print(f"PBP version=0x{info['version']:08x} total={info['total_size']} "
              f"psar_offset=0x{info['psar_offset']:x} psar_size={info['psar_size']}")
    return 0


if __name__ == '__main__':
    sys.exit(main())
