#!/usr/bin/env python3
"""Capture source-port scenarios through the app's normal portable UI path."""
import argparse
from pathlib import Path
import subprocess
import time

parser = argparse.ArgumentParser()
parser.add_argument('--device', default='booted')
parser.add_argument('--output', type=Path,
                    default=Path('docs/verification/parity/port'))
parser.add_argument('screens', nargs='*', default=[
    'catalog', 'catalog-scrolled', 'history', 'downloads', 'profile',
    'filters', 'filters-expanded', 'details', 'chapters', 'comments',
    'reader', 'reader-page', 'reader-comments', 'color-picker', 'search'])
args = parser.parse_args()
args.output.mkdir(parents=True, exist_ok=True)
for screen in args.screens:
    stdout = (args.output / f'{screen}.stdout.log').resolve()
    stderr = (args.output / f'{screen}.stderr.log').resolve()
    for path in (stdout, stderr):
        path.write_text('')
    with stderr.open('w') as log:
        process = subprocess.Popen([
            'xcrun', 'simctl', 'launch', '--terminate-running-process',
            '--console', args.device, 'ru.xitrix.remanga.nxkit',
            f'--capture={screen}'], stdout=log, stderr=subprocess.STDOUT)
    deadline = time.monotonic() + 90
    marker = f'REMANGA_CAPTURE_STATE {screen}'
    while marker not in stdout.read_text(errors='replace') + stderr.read_text(errors='replace'):
        if process.poll() is not None:
            raise RuntimeError(f'App exited before capture: {screen}; inspect {stderr}')
        if time.monotonic() >= deadline:
            raise RuntimeError(f'Capture state timed out: {screen}; inspect {stderr}')
        time.sleep(.25)
    subprocess.run(['xcrun', 'simctl', 'io', args.device, 'screenshot',
                    str(args.output / f'{screen}.png')], check=True)
    (args.output / f'{screen}.txt').write_text(
        stdout.read_text(errors='replace') + stderr.read_text(errors='replace'))
    print(f'Captured {screen}; state still requires manual review.', flush=True)
