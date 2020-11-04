#! /bin/bash
cwd = $(pwd);

# Build directory structure
cp -r aplvoro_deb  ~/aplvoro_3.2.1_x64;

# Move files
cp -r src/img ~/aplvoro_3.2.1_x64/usr/share/;
cp src/manpage/aplvoro.1.gz ~/aplvoro_3.2.1_x64/usr/share/man/;
cp -r src/manual ~/aplvoro_3.2.1_x64/usr/share/manual/;
cp src/pixmaps/591x591/aplvoro.png ~/aplvoro_3.2.1_x64/usr/share/pixmaps/;

# build aplvor and move binary file
cp -r src ~/aplvoro_build;
cd ~/aplvoro_build;
qmake aplvoro.pro;
make;
mv aplvoro ~/aplvoro_3.2.1_x64/usr/bin/;
cd;
dpkg-deb --build aplvoro_3.2.1_x64;


# Cleanup
# rm -r ~/aplvoro_build;
# rm -r ~/aplvoro_3.2.1_x64;


