add_requires("raylib")
add_requires("sol2", {configs = {includes_lua = false}})
add_requires("lua 5.4")

add_rules("mode.debug", "mode.release")

target("mykingdown")
    set_kind("binary")
    add_files("src/*.cpp")
    
    add_packages("raylib", "sol2", "lua")