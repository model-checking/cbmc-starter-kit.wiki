This CBMC tutorial will 
* introduce you to function contracts, and 
* give you the chance to write, check, and use function contracts on real code.  

We assumes that you have some familiarity with CBMC.  We assume that 
* you have run CBMC before, and 
* you have written a simple proof harness to prove the memory safety of a simple function.

This tutorial shows how to use function contracts instead of function stubs in a proof.  We all know that using CBMC to prove the memory safety of a large function can push CBMC to the limit of its capacity.  We often stub out out some of the low-level functions used by the large function to simplify the problem for CBMC.  If the function interacts with the network, for example, we might stub out the `send` and `receive` functions in the network interface: We stub out `send` to return an arbitrary `success` or `failure` return value of the appropriate type, and stub out `receive` to return an arbitrary network packet of the appropriate type.  

Using function stubs in a proof often results in a perfectly acceptable proof. But we must tread carefully if the functions being stubbed out have side effects that can affect memory safety.  For example, suppose the `send` and `receive` functions manipulate a queue of pending packets.  Then the externally observable behavior of the `send` and `receive` functions is more than just the return values modeled by the stubs.

This tutorial shows how to replace stubs in a proof with function contracts.  A function contract is --- among other things --- a description of a function's externally observable behavior.  In particular, it describes how a function can change the memory (outside of the function's local memory) and what values a function can return.  We can prove that a function satisfies its contract, and then use the contract in place of the function in the proofs of other functions.

## Install the tools

Let's begin by installing the latest versions of cbmc and cbmc-viewer.  What follows are instructions taken from our [tool installation](Installation) page.

### Install tool dependencies

On MacOS, run

```
brew install python3 ctags ninja gnuplot graphviz 
python3 -m pip install --upgrade jinja2 voluptuous
```

On Ubuntu, run

```
sudo apt-get install python3 python3-pip ctags ninja-build gnuplot graphviz
python3 -m pip install --upgrade jinja2 voluptuous
```

Replace `python3` with `sudo python3` if you run into permission problems.

### Install cbmc

On MacOS, run
```
brew install cbmc
brew upgrade cbmc
```

On Ubuntu, download the Debian package from the [CBMC release page](https://github.com/diffblue/cbmc/releases/latest) and run 
```
dpkg -i ubuntu-*-cbmc-*-Linux.deb
```

### Install cbmc-viewer

Download the PIP installation package from the [CBMC Viewer release page](https://github.com/awslabs/aws-viewer-for-cbmc/releases/latest) and run
```
python3 -m pip install --upgrade cbmc_viewer-*.whl
```
Replace `python3` with `sudo python3` if you run into permission problems.

### Clone the s2n repository

In this tutorial, we will use the s2n-tls repository for our examples.  Clone the repository with

```
git clone https://github.com/aws/s2n-tls.git 
cd s2n-tls
git submodule update --init --checkout --recursive
pushd tests/cbmc/templates; git checkout master; git pull; popd
pushd tests/litani; git checkout release; git pull; popd
```