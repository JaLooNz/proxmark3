// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table internal header
//
// Internal details; most calling programs do not need this header,
// unless using verilator public meta comments.

#ifndef VERILATED_VFPGA_HF__SYMS_H_
#define VERILATED_VFPGA_HF__SYMS_H_  // guard

#include "verilated.h"

// INCLUDE MODEL CLASS

#include "Vfpga_hf.h"

// INCLUDE MODULE CLASSES
#include "Vfpga_hf___024root.h"

// SYMS CLASS (contains all model state)
class alignas(VL_CACHE_LINE_BYTES) Vfpga_hf__Syms final : public VerilatedSyms {
  public:
    // INTERNAL STATE
    Vfpga_hf* const __Vm_modelp;
    VlDeleter __Vm_deleter;
    bool& __Vm_didInit;

    // MODULE INSTANCE STATE
    Vfpga_hf___024root             TOP;

    // CONSTRUCTORS
    Vfpga_hf__Syms(VerilatedContext* contextp, const char* namep, Vfpga_hf* modelp);
    ~Vfpga_hf__Syms();

    // METHODS
    const char* name() const { return TOP.vlNamep; }
};

#endif  // guard
