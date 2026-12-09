local lopo = require("lopo")

io.write(string.format("this is not tuff version %s",tostring(lopo.version())))
lopo.wait(4)
print(4)
lopo.wait()
print(0 .. " sec but still waits")
lopo.test()
print(lopo.version())
