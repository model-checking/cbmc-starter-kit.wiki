Install the basic tools:

* [CBMC](https://www.cprover.org/cbmc/): Follow the instructions on the [CBMC release page](https://github.com/diffblue/cbmc/releases/latest).
* [CBMC viewer](https://github.com/awslabs/aws-viewer-for-cbmc): Follow the instructions on the [CBMC viewer release page](https://github.com/awslabs/aws-viewer-for-cbmc/releases/latest).

Install the supporting tools (we assume you already have a C compiler and Python3):
* [CBMC viewer](https://github.com/awslabs/aws-viewer-for-cbmc) will require exuberant [ctags](https://sourceforge.net/projects/ctags).
* [CBMC starter kit](..) will require [ninja](https://ninja-build.org/) and [gnuplot](http://www.gnuplot.info/) and [graphviz](https://graphviz.org/) and the python packages [jinja](https://jinja.palletsprojects.com/en/2.11.x/) and [voluptuous](https://pypi.org/project/voluptuous/).

We recommend that you install these supporting tools now since they are so easy to install:

  ```
  On MacOS:   
    brew install ctags ninja gnuplot graphviz
    sudo python3 -m pip install jinja2 voluptuous

  On Ubuntu:  
    sudo apt-get install ctags ninja-build gnuplot graphviz
    sudo python3 -m pip install jinja2 voluptuous

  On Windows: 
    ctags: Download from https://sourceforge.net/projects/ctags
    ninja: Download from https://github.com/ninja-build/ninja/releases
    gnuplot: Download from http://www.gnuplot.info/download.html
    graphviz: Download from https://graphviz.org/download/
    python3 -m pip install jinja2 voluptuous
  ```