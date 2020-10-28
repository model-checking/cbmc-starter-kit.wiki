## Installation

Installing the starter kit involves three steps. Set the variable `CBMC_ROOT` to the root of the CBMC subtree as described in the list of [starter kit directories](CBMC-starter-kit-directories).

* Install [the starter kit](https://github.com/awslabs/aws-templates-for-cbmc-proofs) itself.

  ```
  cd ${CBMC_ROOT}
  git submodule add https://github.com/awslabs/aws-templates-for-cbmc-proofs.git aws-templates-for-cbmc-proofs
  ```

* Install [litani](https://github.com/awslabs/aws-build-accumulator), a build tool used by the starter kit that makes it easy to build and check proofs concurrently.

  ```
  cd ${CBMC_ROOT}
  git submodule add https://github.com/awslabs/aws-build-accumulator.git litani
  ```

* Install [ninja](https://ninja-build.org/), a build tool used by litani.

  ```
  On MacOS:   brew install ninja
  On Ubuntu:  sudo apt-get install ninja-build
  On Windows: Download from https://github.com/ninja-build/ninja/releases
  ```

## Set up

Setting up the starter kit involves two steps:

* Run the [setup script](CBMC-starter-kit-setup-script) to install templates to build and check CBMC proofs.
* Run the [proof setup script](CBMC-starter-kit-setup-proof-script) once for each proof to install templates to build and check a specific CBMC proof.
