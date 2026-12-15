local M = UnLua.Class()

function M:CollectInfo()
    return self.Overridden.CollectInfo(self) + self:GetConfig()
end

return M
