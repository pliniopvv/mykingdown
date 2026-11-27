add_requires("raylib")
add_requires("sol2", {configs = {includes_lua = false}})
add_requires("lua 5.4")

add_rules("mode.debug", "mode.release")

target("mykingdown")
    set_kind("binary")
    add_files("src/*.cpp")
    
    add_packages("raylib", "sol2", "lua")

    on_load(function (target)
        local dir = path.join(os.projectdir(), "thirdparty", "perlin-noise")
        if not os.isdir(dir) then
            os.execv("git", {"clone", "--depth", "1", "https://github.com/2G-Afroz/perlin-noise.git", dir})
        end
        for _, filepath in ipairs(os.files(path.join(dir, "src", "*.cpp"))) do
            if path.filename(filepath) ~= "main.cpp" then
                target:add("files", filepath)
            end
        end
        target:add("includedirs", dir)
        target:add("includedirs", path.join(dir, "include"))
    end)