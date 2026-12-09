#define version "0.1"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "headers/lua.h"
#include "headers/lauxlib.h"

// func alias
// repeats everything
static int vvt(lua_State *L) {
    lua_pushstring(L, version);
    return 1;
}

static int wait(lua_State *L) {
    int n;
    if (lua_isnumber(L, -1) == 0 && lua_isstring(L, -1) == 1 )
    {
        lua_pushstring(L, "Not a number");
        lua_error(L);
    }
    else if (lua_isnumber(L, -1) == 0 && lua_isstring(L, -1) == 0 ) 
    {
        n = 1;
    }
    else 
    {
        n = lua_tonumber(L,-1); 
    }
    if (n <= 0)
    {
        n = 1;
    }
    usleep(n * 1000000);
    return 0;    
} // barebone waits

static int test() {
    printf("tuff");
    return 0;    
} // test

// initialize
int luaopen_lopo(lua_State *L) {
    static const struct luaL_Reg lopo_lib[] = {
        {"wait", wait},
        {"test", test},
        {"version", vvt},
        {NULL,NULL} // must include or else segmentation fault
    };
    luaL_newlib(L, lopo_lib);
    return 1;
}