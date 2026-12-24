# "Moiris-4.0"

add_library(lisburn STATIC

Moira.cpp
)

target_compile_options(lisburn PUBLIC -Wno-unused-parameter)
target_compile_options(lisburn PUBLIC -Wno-unused-but-set-parameter)
target_compile_options(lisburn PUBLIC -Wno-unused-but-set-variable)
target_compile_options(lisburn PUBLIC -Wno-missing-field-initializers)

if(MINGW)
    target_compile_options(lisburn PUBLIC -Wa,-mbig-obj)
endif()
