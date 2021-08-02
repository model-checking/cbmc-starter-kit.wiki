# Primary Tools
The primary tools needed are as follows, though several prerequisites need to be installed first:
* [CBMC](https://www.cprover.org/cbmc/): The C Bounded Model Checker
* [CBMC Viewer](https://github.com/awslabs/aws-viewer-for-cbmc): A report generator for CBMC proofs

# Prerequisites 

To install and run CBMC and the Viewer you need several prerequisites; you likely have some of these installed already:

* [Python3](https://www.python.org/): A scripting language
* [Exuberant Ctags](https://sourceforge.net/projects/ctags/): A source code indexing facility (required for the CBMC Viewer)
* [Ninja](https://ninja-build.org/): A performant build system
* [GnuPlot](http://www.gnuplot.info/): A graph generating tool for reports
* [GraphViz](https://graphviz.org/): Another graph generating tool for reports
* [Jinja2](https://jinja.palletsprojects.com/en/2.11.x/): A template library for Python
* [Voluptuous](https://pypi.org/project/voluptuous/): A Python validation library

## Prerequisite Installation
### MacOS
* If “brew” is not already in your path then install HomeBrew following the instructions on [the HomeBrew home page](https://brew.sh/) 
* If “python3” is not already in your path then use HomeBrew to instal it as follows:

  ```brew install python3```

* Use HomeBrew to install any of the non-Python prerequisites you may be missing

  ```brew install ctags ninja gnuplot graphviz```

* Use the Python pip installer to install any of the Python prerequisites may be missing

  ```sudo python3 -m pip install jinja2 voluptuous```

### Ubuntu
* If python3 and pip are not already installed on your system

  ```sudo apt-get install python3 python3-pip``` 

* Use apt-get to to install any of the non-Python prerequisites you may be missing

  ```sudo apt-get install ctags ninja-build gnuplot graphviz```

* Use the Python pip installer to install any of the Python prerequisites may be missing

  ```sudo python3 -m pip install jinja2 voluptuous```

### Windows
* Download and install any of the non-Python prerequisites you may be missing
    * ctags: Download from https://sourceforge.net/projects/ctags
    * ninja: Download from https://github.com/ninja-build/ninja/releases
    * gnuplot: Download from http://www.gnuplot.info/download.html
    * graphviz: Download from https://graphviz.org/download/
* Use the Python pip installer to install any of the Python prerequisites may be missing

  ```python3 -m pip install jinja2 voluptuous```

# Install Primary Tools

* [CBMC](https://www.cprover.org/cbmc/): Follow the instructions on the [CBMC release page](https://github.com/diffblue/cbmc/releases/latest).
* [CBMC viewer](https://github.com/awslabs/aws-viewer-for-cbmc): Follow the instructions on the [CBMC viewer release page](https://github.com/awslabs/aws-viewer-for-cbmc/releases/latest).
