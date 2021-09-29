This tutorial will introduce you to CBMC function contracts and give you the chance to write, check, and use function contracts on real code.  We assumes that you have some familiarity with CBMC.  We assume, in particular, that you have run CBMC before, and have written a simple proof harness to prove the memory safety of a simple function.

This tutorial focuses on using function contracts instead of function stubs in a proof.  We all know that using CBMC to prove the memory safety of a large function can push CBMC to the limits of its capacity.  We often stub out out some of the low-level functions used by the large function to simplify the problem for CBMC.  For example, if the function interacts with the network, we might stub out the `send` and `receive` functions in the network interface: We stub out `send` to return an arbitrary `success` or `failure` return value of the appropriate type, and stub out `receive` to return an arbitrary network packet of the appropriate type.  

Using function stubs in a proof often results in a perfectly acceptable proof. But we must tread carefully if the functions being stubbed out have side effects that can affect memory safety.  For example, suppose the `send` and `receive` functions manipulate a queue of pending packets.  Then the externally observable behavior of the `send` and `receive` functions is more than just the return values modeled by the stubs.

In this tutorial, we advocate using function contracts instead of stubs in a proof.  A function contract is --- among other things --- a description of a function's externally observable behavior.  In particular, it describes how a function can change the memory (outside of the function's local memory) and what values a function can return.  We can prove that a function satisfies its contract, and then use the contract in place of the function in the proofs of other functions.

## Install the tools

Let's begin by installing the current versions of cbmc and cbmc-viewer following the instructions for MacOS and Ubuntu on the main [tool installation](Installation) page.

### Tool dependencies

On MacOS, install the tool dependencies with:

```
brew install python3 ctags ninja gnuplot graphviz
sudo python3 -m pip install jinja2 voluptuous
```

On Ubuntu, install the tool dependencies with:

```
  sudo apt-get install python3 python3-pip ctags ninja-build gnuplot graphviz
  sudo python3 -m pip install jinja2 voluptuous
```

### CBMC

On MacOS, run
```
brew install cbmc
```

On Ubuntu, download the Debian pages from the CBMC release page

