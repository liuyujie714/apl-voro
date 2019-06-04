# Description
APL@Voro is a program designed to aid in the analysis of lipid bilayer simulations carried out by gromacs.
It calculates the area per lipid and the membrane thickness even for mixed bilayers. Colored Voronoi diagrams
and different types of plots are presented in an interactive environment. When you use APL@Voro in your research please cite:

* Gunther Lukat, Jens Krüger, Björn Sommer: [APL@Voro: A Voronoi-Based Membrane Analysis Tool for GROMACS Trajectories](https://pubs.acs.org/doi/10.1021/ci400172g), J. Chem. Inf. Model.201353112908-2925

# Installation
## Binaries
Installation via binary packages is not available for now. For an older version of APL@Voro binary packages for various Linux distributions and Mac OSX can be found [here](https://sourceforge.net/projects/aplvoro2/files/).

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

### Apple
Coming soon.

# Team
Maintainer since 2018:<br>
Martin Kern, Uni. of Konstanz

Original Developer until 2018:<br>
Gunther Lukat, Bielefeld Uni.

Supervisors:<br>
Björn Sommer, Uni. of Konstanz<br>
Jens Krüger, Uni. of Tübingen

# Changelog 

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