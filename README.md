# Description
APL@Voro is a program designed to aid in the analysis of lipid bilayer simulations carried out by gromacs.
It calculates the area per lipid and the membrane thickness even for mixed bilayers. Colored Voronoi diagrams
and different types of plots are presented in an interactive environment. When you use APL@Voro in your research please cite:

* Gunther Lukat, Jens Krüger, Björn Sommer: [APL@Voro: A Voronoi-Based Membrane Analysis Tool for GROMACS Trajectories](https://pubs.acs.org/doi/10.1021/ci400172g), J. Chem. Inf. Model.201353112908-2925

# Installation
## Debian
https://bitbucket.org/martin-kern/apl-voro/raw/d7d0e80f1a226a6a2a2a91751feb7a3dffd3bd22/aplvoro_3.3.0_x64.deb

## Red-Hat / Fedora
https://bitbucket.org/martin-kern/apl-voro/raw/d7d0e80f1a226a6a2a2a91751feb7a3dffd3bd22/aplvoro-3.3.0-1.x86_64.rpm

## Install from source

### Linux

**Requirements:**

* Qt 5.12.2 or higher
* g++ 7.4.0 or higher
* Eigen3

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

## Version 3.3.0
* The Voronoi view has been overhauled.
    * The tool bar was removed and is replaced by a context menu.
    * Hold the middle mouse buttonm to pan the view.
    * The information from properties table was moved into the selection tree.
    * Hovering the cursor over a Voronoi cell will display details on that cell.
    * Image export includes the legend.
* A position-based algorithm for leaflet detection was added
* Data for 2D plots can be restricted to a selection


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