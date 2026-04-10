Install steps for ET Legacy (Windows x86):
1) Create mod folder: Documents/ETLegacy/oz
2) Copy ALL files from this folder into Documents/ETLegacy/oz
3) Launch with: +set fs_game oz +set vm_game 0 +set vm_cgame 0 +set vm_ui 0

Notes:
- qagame_mp_x86.dll must be present in the oz folder for server/game VM create.
- ui_mp_x86.dll and cgame_mp_x86.dll are loaded by ETL from mod path.
- libgcc_s_dw2-1.dll and libstdc++-6.dll are required runtime deps.
