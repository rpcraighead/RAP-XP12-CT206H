"""Summarize RAP guidance recordings locally. Python 3.9+, standard library."""
import argparse
import csv
import math
from pathlib import Path

MODES = 'HDG NAV GPSS ROLL ALT VS FLC VPATH GS_GP PIT'.split()
FIELDS = 'sim_sec servos fd source alt_ft lateral_dots vertical_dots'.split() + MODES
SOURCES = {0:'NAV1', 1:'NAV2', 2:'GPS1', 3:'GPS2'}

def samples(stream):
    reader = csv.DictReader(stream)
    if not reader.fieldnames or not set(FIELDS).issubset(reader.fieldnames):
        raise ValueError('Expected a RAP flight guidance CSV')
    previous = -1
    for line, row in enumerate(reader, 2):
        try:
            values = {k: float(row[k]) for k in FIELDS}
            if not all(math.isfinite(v) for v in values.values()):
                raise ValueError
            if values['sim_sec'] <= previous or values['sim_sec'] < 0:
                raise ValueError
        except (ValueError, TypeError) as exc:
            raise ValueError(f'Invalid or out-of-order sample at line {line}') from exc
        previous = values['sim_sec']
        yield values

def status(row):
    source = SOURCES.get(row['source'], '?')
    drive = 'AP' if row['servos'] else 'FD' if row['fd'] else 'OFF'
    def names(state):
        labels = [m for m in MODES if row[m] == state]
        return '+'.join(labels).replace('GS_GP', 'GP' if source.startswith('GPS') else 'GS' if source.startswith('NAV') else 'GS/GP') or '-'
    return drive, source, names(2), names(1)

def segments(rows):
    last = None
    for row in rows:
        mode = status(row)
        if last is None or mode != key or row['sim_sec'] - last['sim_sec'] > 1:
            if last is not None:
                yield key, first, last, peaks
            first, key, peaks = row, mode, [0., 0.]
        for i, field in enumerate(('lateral_dots','vertical_dots')):
            peaks[i] = max(peaks[i], abs(row[field]))
        last = row
    if last is not None:
        yield key, first, last, peaks

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recording', type=Path)
    args = parser.parse_args()
    try:
        with args.recording.open(newline='',encoding='utf-8-sig') as stream:
            print('  Sim seconds     Drive CDI   Active              Armed             Feet start/end  Peak |dots| L/V')
            count = 0
            armed_only = set()
            for (drive,src,active,armed), a,b,peaks in segments(samples(stream)):
                count += 1
                for label in ('GP','GS'):
                    if label in armed.split('+'):
                        armed_only.add(label)
                    if label in active.split('+'):
                        armed_only.discard(label)
                print(f"{a['sim_sec']:7.1f}–{b['sim_sec']:7.1f}   {drive:4} {src:5} {active:19} {armed:17} {a['alt_ft']:6.0f} → {b['alt_ft']:6.0f}   {peaks[0]:5.3f} / {peaks[1]:5.3f}")
            if not count:
                raise ValueError('No samples')
            for label in sorted(armed_only):
                print(f'{label} armed without a later active sample in this recording.')
            print('Raw HSI peaks include capture and invalid indications. Verify the source and flags before use.')
    except (OSError, ValueError, csv.Error) as exc:
        parser.error(str(exc))

if __name__ == '__main__':
    main()
