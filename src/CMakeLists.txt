# IRIS - A 68000 SGI Emulator!
# Copyright (C) 2026-2027 starfrost

# Main /src directory makefile

include_directories(${CMAKE_SOURCE_DIR}/src)
include_directories(${CMAKE_SOURCE_DIR}/external/sdl3/include)
include_directories(${CMAKE_SOURCE_DIR}/external/imgui)
include_directories(${CMAKE_SOURCE_DIR}/external/ssls)

add_subdirectory(${CMAKE_SOURCE_DIR}/src/component/cpu/m68k/lisburn)

add_executable(motion

    # Dear Imgui
    ../external/imgui/imgui_draw.cpp
    ../external/imgui/imgui_tables.cpp
    ../external/imgui/imgui_widgets.cpp
    ../external/imgui/imgui.cpp
    ../external/imgui/backends/imgui_impl_sdl3.cpp
    ../external/imgui/backends/imgui_impl_sdlgpu3.cpp

    # Motion Emulator
    main.cpp
    base/emulation.cpp
    base/machine/machine.cpp
    base/filesystem/filesystem.cpp
    base/cvar/cvar.cpp
    component/addrspace.cpp
    component/memory.cpp
    component/cpu/m68k/mc68020_core.cpp

    coherent/coherent_core.cpp
    coherent/coherent_gui_main.cpp
    render/sdl3/render_sdl3_core.cpp
    component/ip2/prom.cpp
    coherent/coherent_gui_logging.cpp
    component/cpu/m68k/mc68020_debug.cpp
    component/ip2/ip2_mmu.cpp
    component/ip2/ip2_duart.cpp
    component/ip2/ip2_rtc.cpp
    component/ip2/ip2_mmu_debug.cpp
    coherent/coherent_gui_imgui.cpp
    coherent/coherent_gui_style.cpp
    base/cmdline/cmdline.cpp
    component/ip2/ip2_duart_debug.cpp
    component/serial/serial.hpp
    component/serial/serial.cpp
    component/ip2/ip2_dip_switches.cpp
    base/event/event.cpp
    base/profile/profile.cpp
    component/mmu/mmu.cpp
    component/multibus/multibus.cpp
    coherent/coherent_system.cpp
    component/keyboard/keyboard_iris.cpp
    component/multibus/multibus_debug.cpp
    render/sdl3/render_sdl3_texture.cpp
    render/render_core.cpp
    render/sdl3/render_sdl3_passes.cpp
    render/sdl3/render_sdl3_debug.cpp

    # "Juniper" (IRIS 2000T / 3000) graphics system
    component/gpu/juniper/uc4/uc4_core.cpp
    component/gpu/juniper/dc4/dc4_core.cpp
    component/gpu/juniper/dc4/dc4_debug.cpp
    component/gpu/juniper/bp3/bp3_core.cpp
    component/gpu/vram.cpp
    render/sdl3/render_sdl3_window.cpp
    base/machine/machine_iris3130.cpp
    component/gpu/juniper/uc4/uc4_debug.cpp
    component/gpu/juniper/uc4/uc4_commands.cpp
    coherent/coherent_editor.cpp
    launcher/launcher.cpp
    component/storage/dsd5217.cpp
    base/profile/profile_cvars.cpp
    component/storage/dsd5217_debug.cpp
    component/ip2/ip2_interrupt.cpp
    component/gpu/juniper/gf2/gf2_ge.cpp
    component/gpu/juniper/gf2/gf2_fbc.cpp
    component/gpu/juniper/gf2/gf2_core.cpp
    component/gpu/juniper/gf2/am2903/am2903_core.cpp
    component/gpu/juniper/gf2/gf2_debug.cpp
    component/gpu/juniper/gf2/am2910/am2910_core.cpp
    coherent/coherent_symbol_format.cpp
    coherent/coherent_symbol_editor.cpp
    
    ui/ui_core.cpp

    component/cpu/6502/6502_core.cpp
    component/cpu/6502/6502_debug.cpp
    component/cpu/6502/6502_op_valid.cpp
    component/cpu/6502/6502_op_invalid.cpp
)

