from pathlib import Path
import tempfile, subprocess, sys
root=Path(__file__).resolve().parents[1]
src=(root/'scripts/Leonida.luau').read_text()
test=(root/'tests/mock.lua').read_text().replace('-- INSERT',src)
with tempfile.TemporaryDirectory() as d:
    f=Path(d)/'check.luau'
    f.write_text(test)
    if len(sys.argv)>1:
        subprocess.run([sys.argv[1],str(f)],check=True)
    else:
        import ctypes as c
        l=c.CDLL('liblua5.4.so.0')
        l.luaL_newstate.restype=c.c_void_p
        s=c.c_void_p(l.luaL_newstate())
        l.luaL_openlibs(s)
        if l.luaL_loadstring(s,test.encode()) or l.lua_pcallk(s,0,0,0,0,None):
            l.lua_tolstring.restype=c.c_char_p
            sys.exit(l.lua_tolstring(s,-1,None))
