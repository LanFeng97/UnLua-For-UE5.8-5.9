#include "UnLua.h"
#include "Curves/CurveFloat.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

// These extensions ship with the sample project but are optional for UnLua users.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTPSUnLuaSmoke, "UnLua.TPSProject.Smoke",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FTPSUnLuaSmoke::RunTest(const FString& Parameters)
{
    UnLua::FLuaEnv Env;
    return TestTrue(TEXT("Lua extensions and soft object loading"), Env.DoString(TEXT(R"(
        local json = require("rapidjson")
        assert(json.decode(json.encode({value = 42})).value == 42)
        assert(type(require("pb").encode) == "function")
        assert(type(require("socket.core").gettime()) == "number")
        local object = assert(UE.UObject.Load("/Engine/EngineResources/DefaultTexture.DefaultTexture"))
        local soft = UE.FSoftObjectPtr(object)
        assert(soft:LoadSynchronous() == object)
    )")));
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTPSUnLuaReferenceGC, "UnLua.TPSProject.ReferenceGC",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FTPSUnLuaReferenceGC::RunTest(const FString& Parameters)
{
    UnLua::FLuaEnv Env;
    TWeakObjectPtr<UObject> Object = NewObject<UCurveFloat>();
    Env.AddManualObjectReference(Object.Get());
    CollectGarbage(RF_NoFlags, true);
    if (!TestTrue(TEXT("Lua reference keeps object alive"), Object.IsValid()))
        return false;

    Env.RemoveManualObjectReference(Object.Get());
    CollectGarbage(RF_NoFlags, true);
    return TestFalse(TEXT("Released object can be collected"), Object.IsValid());
}

#endif
