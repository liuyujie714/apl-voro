# Description
APL@Voro is a program designed to aid in the analysis of lipid bilayer simulations carried out by gromacs.
It calculates the area per lipid and the membrane thickness even for mixed bilayers. Colored Voronoi diagrams
and different types of plots are presented in an interactive environment. When you use APL@Voro in your research please cite:

* Gunther Lukat, Jens Krüger, Björn Sommer: [APL@Voro: A Voronoi-Based Membrane Analysis Tool for GROMACS Trajectories](https://pubs.acs.org/doi/10.1021/ci400172g), J. Chem. Inf. Model.201353112908-2925

# Installation
## Debian
https://bitbucket.org/martin-kern/apl-voro/raw/331799c9048bb9af32bfdc3ceafa5e36f921a4e2/aplvoro_3.2.1_x64.deb

## Install from source

### Linux

**Requirements:**

* Qt 5.9.5 or higher
* g++ 7.4.0 or higher

Download the source code and unpack the archive. Use following console commands to install APL@Voro in `<path>`.
By default APL@Voro will be installed in `/usr/`.

```shell
    qmake aplvoro.pro PREFIX=<path>
    make
    make install
```

# Team
Maintainer since 2018:

* Martin Kern, Uni. of Konstanz

Original Developer until 2018:

* Gunther Lukat, Bielefeld Uni.

Supervisors:

* Björn Sommer, Royal College of Art
* Jens Krüger, Uni. of Tübingen

# Changelog 

## Version 3.2.1
### New features
* Load multiple simulations and compare them in one session
* Synchronize simulations along specific frames.

### Known issues
* Massive memory leaks
* Image export of the Voronoi view will not include the legend.

## Version 3.1.0
### New features
* New color scales for visualization
* Select first frame, last frame and stride for trajectories

### Bug fixes
* Crash when clicking the middle mose button
* Crash while playing the simulation with some trajectories
* Manual definition of the box size would always create a cube with all sides having the length of the X dimension

### Other changes
* Changed the frame counter from a dropdown list to a spin box
* Manual will be opened in a webbrowser