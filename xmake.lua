set_xmakever("3.0.0")
set_project("NoCompassInDialogue")
set_version("1.1.0")
set_arch("x64")
set_languages("c++23")
set_warnings("allextra")
set_encodings("utf-8")

add_rules("mode.releasedbg")

includes("lib/commonlibsse-ng")

-- One DLL for Skyrim SE, AE and VR: all runtimes are on in CommonLib, Address Library resolves offsets at load time.
target("NoCompassInDialogue")
    set_kind("shared")
    add_deps("commonlibsse-ng")
    add_rules("commonlibsse-ng.plugin", {
        name = "NoCompassInDialogue",
        author = "RandomKid24",
        description = "Hides the compass and quest list during dialogue without editing hudmenu.swf"
    })
    add_files("src/*.cpp")
