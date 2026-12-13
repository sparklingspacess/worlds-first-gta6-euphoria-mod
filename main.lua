local imgName = "IMAGENAME"

function set(name, offset, value)
    local base = getAddress("larp-image-b99f876b74d4a77f.dll")
    writeFloat((base + offset), value)
end

--weird but seems to be correct
local trueInFloatLanguage = 1.0
local falseInFloatLanguage = 0.0

set("EnableStaticBalance", 0x6db399f, trueInFloatLanguage)

--???
set("staticBalance", 0x6db9689, trueInFloatLanguage)

set("fBalanceRecoveryRate", 0x6c43afe, 0.2)

set("MinBalanceDuration", 0x6dabd75, 1.1)

set("MaxBalanceDuration", 0x6dabda1, 3.1)

set("fFrontBalanceMult", 0x6c43812, 5.0)

set("fRearBalanceMult", 0x6c437e6, 2.0)

set("StaggerTimeMin", 0x6c19841, 0.6)

set("StaggerTimeMax", 0x6c1986d, 2.2)
