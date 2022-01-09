#! /bin/bash
# cwd = $(pwd);


# Build directory structure
version='3.3.0';
cp -r aplvoro_deb  ~/HDDU/aplvoro_${version}_x64;
mkdir ~/HDDU/aplvoro_${version}_x64/usr/share/man ~/HDDU/aplvoro_${version}_x64/usr/share/pixmaps;

# Move files
cp -r src/img ~/HDDU/aplvoro_${version}_x64/usr/share/;
cp src/manpage/aplvoro.1.gz ~/HDDU/aplvoro_${version}_x64/usr/share/man/;
cp -r src/manual ~/HDDU/aplvoro_${version}_x64/usr/share/manual/;
cp src/pixmaps/591x591/aplvoro.png ~/HDDU/aplvoro_${version}_x64/usr/share/pixmaps/;

# build aplvoro and move binary file
cp -r src ~/HDDU/aplvoro_build;
cd ~/HDDU/aplvoro_build;
# qmake with static libraries
/usr/local/Qt-5.15.3/bin/qmake -config release aplvoro.pro;
make;
mv aplvoro ~/HDDU/aplvoro_${version}_x64/usr/bin/;
cd ~/HDDU;
dpkg-deb --build aplvoro_${version}_x64;


# Cleanup
rm -r ~/HDDU/aplvoro_build;
rm -r ~/HDDU/aplvoro_${version}_x64;
unset version;


