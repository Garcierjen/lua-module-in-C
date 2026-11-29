#include <stdio.h>
#include <stdlib.h>

#include "headers/lua.h"
#include "headers/lauxlib.h"


// repeats everything
static int say(lua_State *L) {

    char *str;
    asprintf(&str, "echo %s", lua_tostring(L, -1));
    system(str);
    free(str);

    return 0;
}

int luaopen_lopo(lua_State *L) {

    static const struct luaL_Reg lopo_lib[] = {
        {"say", say},
        {NULL, NULL}
    };

    luaL_newlib(L, lopo_lib);

    return 1;
}