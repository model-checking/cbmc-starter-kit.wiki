Install the basic tools:

* [CBMC](https://www.cprover.org/cbmc/): Follow the instructions on the [CBMC release page](https://github.com/diffblue/cbmc/releases/latest).
* [CBMC viewer](https://github.com/awslabs/aws-viewer-for-cbmc): Follow the instructions on the [CBMC viewer release page](https://github.com/awslabs/aws-viewer-for-cbmc/releases/latest).

Install supporting tools (we assume you already have a C compiler and Python3):

* [ctags](https://sourceforge.net/projects/ctags): The [CBMC viewer](https://github.com/awslabs/aws-viewer-for-cbmc) will require exuberant ctags:

  ```
  On MacOS:   brew install ctags
  On Ubuntu:  sudo apt-get install ctags
  On Windows: Download from https://sourceforge.net/projects/ctags
  ```
* [ninja](https://ninja-build.org/): The [CBMC starter kit](https://github.com/awslabs/aws-templates-for-cbmc-proofs) will require ninja:

  ```
  On MacOS:   brew install ninja
  On Ubuntu:  sudo apt-get install ninja-build
  On Windows: Download from https://github.com/ninja-build/ninja/releases
  ```
