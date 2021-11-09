#! /bin/bash
# cwd = $(pwd);

# Build directory structure
cp -r aplvoro_deb  ~/HDDU/aplvoro_3.99.0_x64;

# Move files
cp -r src/img ~/HDDU/aplvoro_3.99.0_x64/usr/share/;
cp src/manpage/aplvoro.1.gz ~/HDDU/aplvoro_3.99.0_x64/usr/share/man/;
cp -r src/manual ~/HDDU/aplvoro_3.99.0_x64/usr/share/manual/;
cp src/pixmaps/591x591/aplvoro.png ~/HDDU/aplvoro_3.99.0_x64/usr/share/pixmaps/;

# build aplvor and move binary file
cp -r src ~/HDDU/aplvoro_build;
cd ~/HDDU/aplvoro_build;
qmake aplvoro.pro;
make;
mv aplvoro ~/HDDU/aplvoro_3.99.0_x64/usr/bin/;
cd ~/HDDU;
dpkg-deb --build aplvoro_3.99.0_x64;


# Cleanup
rm -r ~/HDDU/aplvoro_build;
rm -r ~/HDDU/aplvoro_3.99.0_x64;


