// RUN: %libomptarget-compile-generic
// RUN: env LIBOMPTARGET_DEBUG=KernelArgs %libomptarget-run-generic 2>&1 | \
// RUN:   %fcheck-generic -check-prefix=SEL
// RUN: env LIBOMPTARGET_INFO=1 %libomptarget-run-generic 2>&1 | \
// RUN:   %fcheck-generic -check-prefix=SEL
// RUN: env LIBOMPTARGET_DEBUG=DumpTable %libomptarget-run-generic 2>&1 | \
// RUN:   %fcheck-generic -check-prefix=OTHER --allow-empty
// DataTransfer selects both the INFO data transfer messages and, only in debug
// builds, the debug messages of the same type.
// RUN: %if libomptarget-debug %{ env LIBOMPTARGET_DEBUG=DataTransfer \
// RUN:   %libomptarget-run-generic 2>&1 | %fcheck-generic -check-prefix=XFER-DBG %}
// RUN: %if !libomptarget-debug %{ env LIBOMPTARGET_DEBUG=DataTransfer \
// RUN:   %libomptarget-run-generic 2>&1 | %fcheck-generic -check-prefix=XFER \
// RUN:   --implicit-check-not='-->' %}

#include <stdio.h>

int main() {
  int A[64];
  int S = 3;
#pragma omp target map(tofrom : A) firstprivate(S)
  {
    A[0] = S;
  }
  return 0;
}

// SEL: with {{[0-9]+}} arguments:
// OTHER-NOT: with {{[0-9]+}} arguments:

// XFER: info: Copying data from host to device
// XFER: info: Copying data from device to host

// XFER-DBG: --> Copying data from host to device
// XFER-DBG: --> Copying data from device to host
// XFER-DBG: --> Synchronization complete, running post-processing
