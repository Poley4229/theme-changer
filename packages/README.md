To build the a .deb file:

Place compiled program into "deb/theme-changer-amd64-Linux/usr/bin/".

Run "dpkg-deb --build theme-changer-amd64-linux" to build.

Note when changing version changes must be made in the control file, version.h and the CMakeLists.txt
