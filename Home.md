The [C Bounded Model Checker](https://www.cprover.org/cbmc/) (CBMC) is a bounded model checker for C code.  This wiki describes how to install CBMC, how to use a CBMC starter kit that makes it easy to write proofs, and how to learn to write CBMC proofs.

* [Installation](Installation) of CBMC and CBMC viewer
* [CBMC starter kit](CBMC-starter-kit) manual
  * [Installation](CBMC-starter-kit-installation) of the starter kit
    * [setup.py](CBMC-starter-kit-setup-script)
    * [setup-proof.py](CBMC-starter-kit-setup-proof-script)
    * [Makefile.common](CBMC-starter-kit-makefile-common)
    * [Makefile-project-defines](CBMC-starter-kit-makefile-project-defines)
    * [Makefile-project-targets](CBMC-starter-kit-makefile-project-targets)
    * [litani manual](https://awslabs.github.io/aws-build-accumulator)
  * [Writing proofs](CBMC-starter-kit-writing-proofs) with the starter kit
    * [Makefile](CBMC-starter-kit-makefile)
        * [Proof harness](CBMC-starter-kit-harness)
  * [Running proofs](CBMC-starter-kit-running-proofs) with the starter kit
    * [run-cbmc-proofs.py](CBMC-starter-kit-run-proofs-script)
* [CBMC tutorial](CBMC-tutorial)
  * [Simple proofs](Simple-proofs)
  * [Proof harnesses](Proof-harnesses)
  * [Function contracts](Function-contracts)
  * [Function contract tutorial](Function-contract-tutorial)
* CBMC training
  * [Plan your proof](Plan-your-proof): How organize your proof, estimate the effort involved, and estimate the return on investment
  * [Write a good proof](Write-a-good-proof): What does a good proof look like?
  * [Debug an error trace](Debug-an-error-trace): How to debug and repair an issue discovered by CBMC
  * [Code for verification](Code-for-verification): How to write code to make it easy to prove with CBMC
  * [Code review for proofs](Code-review-for-proofs): A checklist for proof writers and reviewers to know when a proof is done
  * [Frequently Asked Questions](Frequently-Asked-Questions)
* [Contributors](Contributors) to this project
