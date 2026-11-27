#!/usr/bin/env python3
"""Compile iOS bundle resources for CMake's Ninja generator (no Xcode phase)."""
import argparse
from pathlib import Path
import plistlib
import shutil
import subprocess

parser = argparse.ArgumentParser()
parser.add_argument('--bundle', type=Path, required=True)
parser.add_argument('--resources', type=Path, required=True)
args = parser.parse_args()
bundle = args.bundle.resolve()
resources = args.resources.resolve()

def run(*command):
    subprocess.run(command, check=True)

run('xcrun', '--sdk', 'iphonesimulator', 'ibtool', '--compile',
    str(bundle / 'Splash.storyboardc'),
    str(resources / 'iphoneos' / 'Splash.storyboard'),
    '--minimum-deployment-target', '15.0')
partial = bundle.parent / 'simulator-assets-info.plist'
run('xcrun', '--sdk', 'iphonesimulator', 'actool',
    str(resources / 'Images.xcassets'), '--compile', str(bundle),
    '--platform', 'iphonesimulator', '--minimum-deployment-target', '15.0',
    '--target-device', 'iphone', '--target-device', 'ipad', '--app-icon', 'AppIcon',
    '--output-partial-info-plist', str(partial))
info_path = bundle / 'Info.plist'
with info_path.open('rb') as f:
    info = plistlib.load(f)
with partial.open('rb') as f:
    info.update(plistlib.load(f))
info.update(CFBundleSupportedPlatforms=['iPhoneSimulator'],
            DTPlatformName='iphonesimulator', MinimumOSVersion='15.0',
            UIDeviceFamily=[1, 2], LSRequiresIPhoneOS=True)
with info_path.open('wb') as f:
    plistlib.dump(info, f)
# Xcode compiles these source resources rather than shipping the source files.
for name in ['Images.xcassets', 'Splash.storyboard']:
    path = bundle / name
    if path.is_dir():
        shutil.rmtree(path)
    elif path.exists():
        path.unlink()
run('codesign', '--force', '--sign', '-', str(bundle))
