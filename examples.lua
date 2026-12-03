-- examples file

examples = {
    "ping-pong",  -- by @gitduck6
    "block-stacker",  -- by @abdulrahman-103
    "snake", -- by @btwmarcel
    "mines", -- by @gosti37
    "ghost-chase", -- by @ayxan20145-prog
}

for _, name in ipairs(examples) do
    target(name)
    set_kind("binary")
    add_files("examples/".. name .. "/" .. name ..".cpp")
    add_deps("vexa")
    target_end()
end
