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

## The tutorial problem

In the [s2n-tls](https://github.com/aws/s2n-tls) repository, the function [s2n_stuffer_certificate_from_pem](https://github.com/aws/s2n-tls/blob/fe8df74ddafb712d3141056107db7228b19b6ef7/stuffer/s2n_stuffer_pem.c#L163) is an example of a large function that calls another function [s2n_stuffer_skip_to_char](https://github.com/aws/s2n-tls/blob/c36453d472a639e18c91dd157d064f8be3200c72/stuffer/s2n_stuffer_text.c#L111) indirectly via other functions.  The current memory safety proof for [s2n_stuffer_certificate_from_pem](https://github.com/aws/s2n-tls/blob/fe8df74ddafb712d3141056107db7228b19b6ef7/stuffer/s2n_stuffer_pem.c#L163) is in the directory [tests/cbmc/proofs/s2n_stuffer_certificate_from_pem](https://github.com/aws/s2n-tls/tree/fe8df74ddafb712d3141056107db7228b19b6ef7/tests/cbmc/proofs/s2n_stuffer_certificate_from_pem).  If we look at the [Makefile](https://github.com/aws/s2n-tls/blob/fe8df74ddafb712d3141056107db7228b19b6ef7/tests/cbmc/proofs/s2n_stuffer_certificate_from_pem/Makefile) for this memory safety proof, we notice two things.

First, the proof depends on a bound on the maximum size of the blob containing the certificate:
```
MAX_BLOB_SIZE = 10
DEFINES += -DMAX_BLOB_SIZE=$(MAX_BLOB_SIZE)
```

Second, the proof depends on stubs for several functions including the function [s2n_stuffer_skip_to_char](https://github.com/aws/s2n-tls/blob/c36453d472a639e18c91dd157d064f8be3200c72/stuffer/s2n_stuffer_text.c#L111):
```
PROOF_SOURCES += $(PROOF_STUB)/s2n_stuffer_read_expected_str.c
PROOF_SOURCES += $(PROOF_STUB)/s2n_stuffer_skip_expected_char.c
PROOF_SOURCES += $(PROOF_STUB)/s2n_stuffer_skip_to_char.c
PROOF_SOURCES += $(PROOF_STUB)/s2n_stuffer_skip_whitespace.c
```

If we look at this [stub for s2n_stuffer_skip_to_char](https://github.com/aws/s2n-tls/blob/fe8df74ddafb712d3141056107db7228b19b6ef7/tests/cbmc/stubs/s2n_stuffer_skip_to_char.c)
```
int s2n_stuffer_skip_to_char(struct s2n_stuffer *stuffer, const char target)
{
    POSIX_PRECONDITION(s2n_stuffer_validate(stuffer));
    return nondet_bool() ? S2N_SUCCESS : S2N_FAILURE;
}
```
we see that it checks that the stuffer is well-formed and return arbitrarily either success or failure. You can't get much stubbier than that!  If you look at the [implementation of s2n_stuffer_skip_to_char](https://github.com/aws/s2n-tls/blob/c36453d472a639e18c91dd157d064f8be3200c72/stuffer/s2n_stuffer_text.c#L111) 
```
int s2n_stuffer_skip_to_char(struct s2n_stuffer *stuffer, const char target)
{
    POSIX_PRECONDITION(s2n_stuffer_validate(stuffer));
    while (s2n_stuffer_data_available(stuffer) > 0) {
        if (stuffer->blob.data[stuffer->read_cursor] == target) {
            break;
        }
        stuffer->read_cursor += 1;
    }
    POSIX_POSTCONDITION(s2n_stuffer_validate(stuffer));
    return S2N_SUCCESS;
}
```
you see that the function checks that the stuffer is well-formed on entry and exit, but it also advances the stuffer's read cursor.  That's something not modeled by the stub.  Let's write a function contract for [s2n_stuffer_skip_to_char](https://github.com/aws/s2n-tls/blob/c36453d472a639e18c91dd157d064f8be3200c72/stuffer/s2n_stuffer_text.c#L111), and use this function contract in place of the stub in the proof of [s2n_stuffer_certificate_from_pem](https://github.com/aws/s2n-tls/blob/fe8df74ddafb712d3141056107db7228b19b6ef7/stuffer/s2n_stuffer_pem.c#L163).

## Function contracts

A function contract has three components
* *requires clauses* that describe *preconditions* that are required to be true when the function is called (perhaps the function must be called with pointers that are nonnull),
* *ensures clauses* that describe *postconditions* and are certain to be true when the function returns (perhaps the return value is either NULL or points to a space in a string), and
* *assigns clauses* the describe the *write set* that is the set of memory locations the function is allowed to modify (and only memory locations in the write set are modified by the function).

When writing requires and ensures clauses, it is convenient to be able to refer to
* the *return value* for the functions, and
* the *old value* of a variable, making it easy to refer within a requires or ensures clause both the values of a variable immediately before and after the function invocation.

CBMC provides a collection of `__CPROVER` intrinsic functions to refer to concepts like requires clauses, but the s2n repository uses its own names via a set of [preprocessor macros](https://github.com/aws/s2n-tls/blob/6de5de43f4def520c6e06d8a50681d01837cc640/utils/s2n_ensure.h)
```
#    define CONTRACT_REQUIRES(...) __CPROVER_requires(__VA_ARGS__)
#    define CONTRACT_ENSURES(...) __CPROVER_ensures(__VA_ARGS__)
#    define CONTRACT_ASSIGNS(...) __CPROVER_assigns(__VA_ARGS__)
#    define CONTRACT_RETURN_VALUE (__CPROVER_return_value)
#
```
and we will use these names in this tutorial.  For the old value of a variable `x`, we write `__CPROVER_old(x)`.


