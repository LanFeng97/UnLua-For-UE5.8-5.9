// Tencent is pleased to support the open source community by making UnLua available.
// 
// Copyright (C) 2019 Tencent. All rights reserved.
//
// Licensed under the MIT License (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at
//
// http://opensource.org/licenses/MIT
//
// Unless required by applicable law or agreed to in writing, 
// software distributed under the License is distributed on an "AS IS" BASIS, 
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. 
// See the License for the specific language governing permissions and limitations under the License.

#include "LuaDeadLoopCheck.h"
#include "LuaEnv.h"

namespace UnLua
{
    int32 FDeadLoopCheck::Timeout = 0;

    FDeadLoopCheck::FDeadLoopCheck(FLuaEnv* Env)
        : Env(Env)
    {
    }

    TUniquePtr<FDeadLoopCheck::FGuard> FDeadLoopCheck::MakeGuard()
    {
        // Nested calls share the outer deadline. Leave debugger/profiler hooks alone.
        if (Timeout <= 0 || Deadline != 0.0 || lua_gethook(Env->GetMainState()))
            return nullptr;
        return MakeUnique<FGuard>(this);
    }

    FDeadLoopCheck::FGuard::FGuard(FDeadLoopCheck* Owner)
        : Owner(Owner)
    {
        // Check on the VM thread, without a worker retaining a guard past its lifetime.
        Owner->Deadline = FPlatformTime::Seconds() + Timeout;
        lua_sethook(Owner->Env->GetMainState(), CheckTimeout, LUA_MASKCOUNT, 10000);
    }

    FDeadLoopCheck::FGuard::~FGuard()
    {
        lua_State* L = Owner->Env->GetMainState();
        if (lua_gethook(L) == CheckTimeout)
            lua_sethook(L, nullptr, 0, 0);
        Owner->Deadline = 0.0;
    }

    void FDeadLoopCheck::FGuard::CheckTimeout(lua_State* L, lua_Debug* ar)
    {
        // Coroutines can inherit a hook and run again after its guard has ended.
        const auto* Env = FLuaEnv::FindEnv(L);
        const double Deadline = Env ? Env->GetDeadLoopCheck()->Deadline : 0.0;
        if (Deadline != 0.0 && FPlatformTime::Seconds() < Deadline)
            return;

        lua_sethook(L, nullptr, 0, 0);
        if (Deadline != 0.0)
            luaL_error(L, "lua script exec timeout");
    }
}
