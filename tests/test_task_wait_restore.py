"""Repeated-load regression using an already running, paused MMX test profile.

Launch through normal Play with an isolated save directory, then supply its
debug port and --save-dir. Slots 6, 7 and 8 must be unused. No game is built
or launched here. The engine supplies the TCP client.
"""
import argparse
import json
import os
from pathlib import Path
import struct
import sys
import time


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, required=True)
    parser.add_argument('--save-dir', type=Path, required=True)
    parser.add_argument('--engine', type=Path, default=Path(os.environ.get(
        'SNESRECOMP_ROOT', Path(__file__).resolve().parents[1] / 'snesrecomp')))
    args = parser.parse_args()
    sys.path.insert(0, str(args.engine / 'tools'))
    from sneslib.client import GameplayClient

    paths = {slot: args.save_dir / f'save{slot}.sav' for slot in (6, 7, 8)}
    if any(path.exists() for path in paths.values()):
        raise RuntimeError('Use an isolated profile with unused slots 6–8')

    # The title asserts the 464-byte MMXT v27 ABI in mmx_rtl.c. Inspect its
    # actual serialized continuation, rather than duplicating the scheduler.
    def task(path, slot):
        data = path.read_bytes()
        tag = struct.pack('<II', 0x4D4D5854, 27)
        offset = data.index(tag)
        chunk = data[offset:offset + 464]
        resume = chunk[250 + slot * 30:280 + slot * 30]
        return dict(occupied=chunk[32 + slot], resume=resume.hex(),
                    valid=resume[0], pc=f"${struct.unpack_from('<H', resume, 2)[0]:04X}",
                    handler=f"${struct.unpack_from('<H', chunk, 40 + slot * 2)[0]:04X}",
                    base_s=f"${struct.unpack_from('<H', chunk, 68 + slot * 2)[0]:04X}")

    with GameplayClient(args.port, timeout=30) as game:
        def q(command):
            reply = game.query(command, retry=False)
            if 'error' in reply:
                raise RuntimeError(reply)
            return reply

        def step():
            before = q('frame')['frame']
            q('runtime_refresh')
            while True:
                status = q('runtime_status')
                if status['paused'] and not status['pending'] and status['frame'] != before:
                    return status['frame']
                time.sleep(.01)

        def save(slot):
            q(f'savestate {slot}')
            while not paths[slot].with_suffix('.sav.thumb').exists():
                q('runtime_status')
                time.sleep(.01)
            # The normal slot writer creates the thumbnail only after the
            # complete title snapshot has been closed successfully.
            return task(paths[slot], selected)

        assert q('runtime_status')['paused'], 'Pause the test profile first'
        for _ in range(600):
            ram = bytes.fromhex(q('read_ram 30 112')['hex'])
            selected = next((i for i in range(7)
                             if ram[i * 16] == 2 and ram[i * 16 + 1] >= 4), None)
            if selected is not None:
                break
            step()
        else:
            raise AssertionError('No multi-frame task wait found during boot')
        initial = dict(frame=q('frame')['frame'], slot=selected,
                       countdown=ram[selected * 16 + 1])
        first = save(8)
        assert first['occupied'] and first['valid'], first
        q('loadstate 8')
        step()  # Still waiting: no host fiber has been recreated.
        second = save(7)
        q('loadstate 7')
        step()
        third = save(6)
        assert second == first, (initial, first, second)
        assert third == first, (initial, first, third)
        print(json.dumps(dict(initial=initial, before=first, after_one_frame=second,
                              after_second_load=third, passed=True), indent=2))


if __name__ == '__main__':
    main()
