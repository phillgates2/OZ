#!/usr/bin/env python3
"""Generate project information in various formats from info.db"""

import sys
import re
import datetime
import subprocess
from xml.sax.saxutils import escape

def parse_info_db(filename):
    """Parse the info.db file into a dictionary"""
    info = {}
    current_section = None
    
    with open(filename, 'r') as f:
        for line in f:
            line = line.rstrip()
            
            # Skip empty lines and comments
            if not line or line.startswith('#'):
                continue
            
            # Section marker
            if line.startswith('::'):
                current_section = line[2:].strip()
                continue
            
            # Key-value pair
            if '=' in line:
                key, value = line.split('=', 1)
                key = key.strip()
                value = value.strip()
                
                if current_section:
                    section_key = f"{current_section}.{key}"
                    info[section_key] = value
                else:
                    info[key] = value
    
    return info

def generate_makefile(info, platform=None):
    """Generate makefile format output"""
    lines = []
    
    # Global variables
    if 'name' in info:
        lines.append(f'PROJECT.name = {info["name"]}')
    if 'namef' in info:
        lines.append(f'PROJECT.namef = {info["namef"]}')
    if 'namex' in info:
        lines.append(f'PROJECT.namex = {info["namex"]}')
    
    if 'versionMajor' in info:
        lines.append(f'PROJECT.versionMajor = {info["versionMajor"]}')
    if 'versionMinor' in info:
        lines.append(f'PROJECT.versionMinor = {info["versionMinor"]}')
    if 'versionPoint' in info:
        lines.append(f'PROJECT.versionPoint = {info["versionPoint"]}')
    
    # Derived variables
    if 'name' in info and 'versionMajor' in info and 'versionMinor' in info and 'versionPoint' in info:
        # Construct packageBase: e.g., "ozbuild220-2.2.0"
        version_tuple = f'{info["versionMajor"]}.{info["versionMinor"]}.{info["versionPoint"]}'
        package_base = f'{info["name"]}-{version_tuple}'
        lines.append(f'PROJECT.packageBase = {package_base}')
        
        # Construct pk3 filename
        pk3_name = f'{package_base}.pk3'
        lines.append(f'PROJECT.pk3 = {pk3_name}')
        
        platform_names = {
            'linux': 'Linux',
            'linux64': 'Linux',
            'mingw': 'Windows',
            'mingw64': 'Windows',
            'osx': 'OSX',
            'windows': 'Windows',
        }
        if platform and platform in platform_names:
            lines.append(f'PROJECT.platformName = {platform_names[platform]}')
    
    # Platform-specific  
    for section in ['linux', 'mingw', 'osx', 'windows', 'linux64', 'mingw64']:
        section_key = f'{section}.platformName'
        if section_key in info:
            lines.append(f'{section.upper()}_PLATFORM_NAME = {info[section_key]}')
    
    # Variant-specific
    for section in ['release', 'debug']:
        section_key = f'{section}.buildRelease'
        if section_key in info:
            val = 'true' if info[section_key] == 'true' else 'false'
            lines.append(f'{section.upper()}_BUILD_RELEASE = {val}')
    
    return '\n'.join(lines) + '\n'

def generate_header(info, platform=None):
    """Generate C header format output"""
    lines = []
    lines.append('#pragma once')
    lines.append('')
    lines.append('/* Auto-generated from project/info.db */')
    lines.append('')
    
    # Global macros
    if 'name' in info:
        # Use namex if it looks like a valid identifier, otherwise derive from name
        name_macro = None
        if 'namex' in info:
            namex = info['namex']
            # Check if it's a valid C identifier (alphanumeric and underscore only)
            if namex.replace('_', '').isalnum() and not namex[0].isdigit():
                name_macro = namex
        
        if not name_macro:
            name_macro = f'OZBUILD_{info["name"].upper()}'
        lines.append(f'#define {name_macro} 1')
    
    if 'versionMajor' in info and 'versionMinor' in info and 'versionPoint' in info:
        major = info['versionMajor']
        minor = info['versionMinor']
        point = info['versionPoint']
        lines.append(f'#define PROJECT_VERSION "{major}.{minor}.{point}"')
        lines.append(f'#define PROJECT_VERSION_MAJOR {major}')
        lines.append(f'#define PROJECT_VERSION_MINOR {minor}')
        lines.append(f'#define PROJECT_VERSION_POINT {point}')
    
    # Platform-specific defines (use provided platform, otherwise infer host platform).
    selected_platform = platform.lower() if platform else None
    if not selected_platform:
        if sys.platform.startswith('linux'):
            selected_platform = 'linux'
        elif sys.platform.startswith('win'):
            selected_platform = 'windows'
        elif sys.platform == 'darwin':
            selected_platform = 'osx'

    if selected_platform:
        # Map platform identifiers to C macro names
        platform_defines = {
            'linux': 'OZBUILD220_LINUX',
            'linux64': 'OZBUILD220_LINUX64',
            'mingw': 'OZBUILD220_MINGW',
            'mingw64': 'OZBUILD220_MINGW64',
            'osx': 'OZBUILD220_OSX',
            'windows': 'OZBUILD220_WINDOWS',
        }
        
        platform_macro = platform_defines.get(selected_platform)
        if platform_macro:
            build_name = info.get('name', 'OZBUILD220').upper()
            # Define the platform-specific macro with the project name prefix
            # Extract just the last part if it has a pattern
            macro_base = build_name.replace('-', '_').replace('.', '_')
            # Use the simplified macro name that matches the expected pattern
            lines.append(f'#define {platform_macro} 1')

    # Legacy ozbuild220 metadata macros consumed by game/cgame/ui code.
    name = info.get('name', 'ozbuild220')
    namex = info.get('namex', name)
    major = info.get('versionMajor', '0')
    minor = info.get('versionMinor', '0')
    point = info.get('versionPoint', '0')
    version = f'{major}.{minor}.{point}'
    package_base = f'{name}-{version}'
    pk3 = f'{package_base}.pk3'
    title = f'{name} {version}'
    titlex = f'{namex} {version}'
    website = info.get('website', '')
    irc = info.get('irc', '')

    build_release = info.get('release.buildRelease', info.get('buildRelease', 'false')).lower() == 'true'
    build_stability = 'release' if build_release else 'development'
    build_target = f'{selected_platform or "unknown"}-{"release" if build_release else "debug"}'
    build_date = datetime.date.today().isoformat() if info.get('buildDate', 'disable').lower() == 'enable' else ''

    repo_uuid = _git_value(['git', 'rev-parse', 'HEAD']) if info.get('repoUUID', 'disable').lower() == 'enable' else ''
    repo_lc_rev = _git_value(['git', 'rev-parse', '--short', 'HEAD']) if info.get('repoLCRev', 'disable').lower() == 'enable' else ''
    repo_lc_date = _git_value(['git', 'log', '-1', '--format=%cs']) if info.get('repoLCDate', 'disable').lower() == 'enable' else ''

    lines.append(f'#define OZBUILD220_name "{_c_escape(name)}"')
    lines.append(f'#define OZBUILD220_namex "{_c_escape(namex)}"')
    lines.append(f'#define OZBUILD220_version "{_c_escape(version)}"')
    lines.append(f'#define OZBUILD220_packageBase "{_c_escape(package_base)}"')
    lines.append(f'#define OZBUILD220_pk3 "{_c_escape(pk3)}"')
    lines.append(f'#define OZBUILD220_title "{_c_escape(title)}"')
    lines.append(f'#define OZBUILD220_titlex "{_c_escape(titlex)}"')
    lines.append(f'#define OZBUILD220_website "{_c_escape(website)}"')
    lines.append(f'#define OZBUILD220_irc "{_c_escape(irc)}"')
    lines.append(f'#define OZBUILD220_buildStability "{_c_escape(build_stability)}"')
    lines.append(f'#define OZBUILD220_buildTarget "{_c_escape(build_target)}"')
    lines.append(f'#define OZBUILD220_buildDate "{_c_escape(build_date)}"')
    lines.append(f'#define OZBUILD220_repoUUID "{_c_escape(repo_uuid)}"')
    lines.append(f'#define OZBUILD220_repoLCRev "{_c_escape(repo_lc_rev)}"')
    lines.append(f'#define OZBUILD220_repoLCDate "{_c_escape(repo_lc_date)}"')
    
    return '\n'.join(lines) + '\n'

def generate_m4(info):
    """Generate m4 format output"""
    lines = []
    lines.append('dnl Auto-generated from project/info.db')
    lines.append('')
    
    # Global defines
    if 'name' in info:
        lines.append(f'define(`PROJECT_NAME\', `{info["name"]}\')')
    if 'namef' in info:
        lines.append(f'define(`PROJECT_NAMEF\', `{info["namef"]}\')')
    
    if 'versionMajor' in info and 'versionMinor' in info and 'versionPoint' in info:
        major = info['versionMajor']
        minor = info['versionMinor']
        point = info['versionPoint']
        lines.append(f'define(`PROJECT_VERSION\', `{major}.{minor}.{point}\')')
        lines.append(f'define(`PROJECT_VERSION_MAJOR\', `{major}\')')
        lines.append(f'define(`PROJECT_VERSION_MINOR\', `{minor}\')')
        lines.append(f'define(`PROJECT_VERSION_POINT\', `{point}\')')
    
    if 'website' in info:
        lines.append(f'define(`PROJECT_WEBSITE\', `{info["website"]}\')')
    
    return '\n'.join(lines) + '\n'

def _git_value(args):
    """Return git command output or empty string when unavailable."""
    try:
        out = subprocess.check_output(args, stderr=subprocess.DEVNULL, text=True).strip()
        return out
    except Exception:
        return ""


def _c_escape(value):
    """Escape a Python string for use as a C string literal body."""
    return str(value).replace('\\', '\\\\').replace('"', '\\"')

def generate_xml_entities(info):
    """Generate DocBook XML entities expected by doc/book sources."""
    name = info.get('name', 'ozbuild220')
    website = info.get('website', '')
    if website and not re.match(r'^[a-zA-Z][a-zA-Z0-9+.-]*://', website):
        website = f'https://{website}'

    major = info.get('versionMajor', '0')
    minor = info.get('versionMinor', '0')
    point = info.get('versionPoint', '0')
    version = f'{major}.{minor}.{point}'
    package_base = f'{name}-{version}'
    pk3 = f'{package_base}.pk3'
    title = f'{name} {version}'

    # Legacy build stability for docs; release section overrides global default.
    build_release = info.get('release.buildRelease', info.get('buildRelease', 'false')).lower() == 'true'
    build_stability = 'release' if build_release else 'development'

    repo_lc_rev = _git_value(['git', 'rev-parse', '--short', 'HEAD']) or 'unknown'
    repo_uuid = _git_value(['git', 'rev-parse', 'HEAD']) or 'unknown'
    build_date = datetime.date.today().isoformat()

    entities = {
        'project:name': name,
        'project:website': website,
        'project:version': version,
        'project:packageBase': package_base,
        'project:pk3': pk3,
        'project:title': title,
        'project:repoLCRev': repo_lc_rev,
        'project:repoUUID': repo_uuid,
        'project:buildDate': build_date,
        'project:buildStability': build_stability,
    }

    lines = []
    lines.append('<!-- Auto-generated from project/info.db -->')
    for key in sorted(entities.keys()):
        lines.append(f'<!ENTITY {key} "{escape(str(entities[key]))}">')
    return '\n'.join(lines) + '\n'

def main():
    if len(sys.argv) < 3:
        print("Usage: info.py [-mk|-h|-m4|-xml] info.db", file=sys.stderr)
        sys.exit(1)
    
    flag = sys.argv[1]
    platform = None
    db_file = None
    
    # Parse arguments: handle -p flag for platform
    i = 1
    while i < len(sys.argv) - 1:
        if sys.argv[i] == '-p' and i + 1 < len(sys.argv) - 1:
            platform = sys.argv[i + 1]
            i += 2
        elif sys.argv[i] in ['-mk', '-h', '-m4', '-xml']:
            flag = sys.argv[i]
            i += 1
        else:
            i += 1
    
    db_file = sys.argv[-1]  # Last argument is always the db file
    
    info = parse_info_db(db_file)
    
    if flag == '-mk':
        print(generate_makefile(info, platform), end='')
    elif flag == '-h':
        print(generate_header(info, platform), end='')
    elif flag == '-m4':
        print(generate_m4(info), end='')
    elif flag == '-xml':
        print(generate_xml_entities(info), end='')
    else:
        print(f"Unknown flag: {flag}", file=sys.stderr)
        sys.exit(1)

if __name__ == '__main__':
    main()
