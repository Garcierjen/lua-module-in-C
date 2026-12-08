#include <stdio.h>
#include <stdlib.h>
#include "headers/lua.h"
#include "headers/lauxlib.h"

// func alias
// repeats everything
static int say(lua_State *L) {
    char *str;
    asprintf(&str, "echo %s", lua_tostring(L, -1)); // allocate
    system(str); // execute
    free(str); // free
    return 0;
}

static int foo(lua_State *L) {
    int n = lua_gettop(L);    /* number of arguments */
    lua_Number sum = 0;
    int i;
    for (i = 1; i <= n; i++) {
        if (!lua_isnumber(L, i)) {
            lua_pushstring(L, "incorrect argument");
            lua_error(L);
        }
        sum += lua_tonumber(L, i);
    }
    lua_pushnumber(L, sum/n);        /* first result */
    lua_pushnumber(L, sum);         /* second result */
    return 2;                   /* number of results */
} // from doc

// initialize
int luaopen_lopo(lua_State *L) {
    static const struct luaL_Reg lopo_lib[] = {
        {"say", say},
        {"foo", foo},
        {NULL, NULL}
    };
    luaL_newlib(L, lopo_lib);
    return 1;
}