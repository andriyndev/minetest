#include "lua_api/l_node_modifier.h"
#include "lua_api/l_internal.h"
#include "cpp_api/s_base.h"
#include "node_modifier.h"
#include "server.h"
#include "util/string.h"

int ModApiNodeModifier::l_register_node_modifier_raw(lua_State *L)
{
	NO_MAP_LOCK_REQUIRED;

	luaL_checktype(L, 1, LUA_TTABLE);
	int table = 1;

	NodeModifierManager *nmod = getServer(L)->getWritableNodeModifierManager();

	std::string name;
	lua_getfield(L, table, "name");
	luaL_checktype(L, -1, LUA_TSTRING);
	name = readParam<std::string>(L, -1);

	if (!isValidModScopedName(name))
		throw LuaError("Node modifier name must have the format modname:name "
				"with letters, digits and underscores (lowercase modname)");

	NodeModifier mod(name);
	u16 inserted_id = nmod->add(std::move(mod));
	if (inserted_id == MODIFIER_IGNORE || inserted_id >= MAX_REGISTERED_NODE_MODIFIERS) {
		throw LuaError("Number of registerable node modifiers (about "
				+ itos(MAX_REGISTERED_NODE_MODIFIERS) + ") exceeded: " + name);
	}

	return 0;
}

void ModApiNodeModifier::Initialize(lua_State *L, int top)
{
	API_FCT(register_node_modifier_raw);
}
