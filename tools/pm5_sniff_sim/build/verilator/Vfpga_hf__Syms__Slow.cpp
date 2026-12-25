// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Symbol table implementation internals

#include "Vfpga_hf__pch.h"

Vfpga_hf__Syms::Vfpga_hf__Syms(VerilatedContext* contextp, const char* namep, Vfpga_hf* modelp)
    : VerilatedSyms{contextp}
    // Setup internal state of the Syms class
    , __Vm_modelp{modelp}
    , __Vm_didInit{modelp->m_didInit}
    // Setup top module instance
    , TOP{this, namep}
{
    // Check resources
    Verilated::stackCheck(184);
    // Setup sub module instances
    // Configure time unit / time precision
    _vm_contextp__->timeunit(-12);
    _vm_contextp__->timeprecision(-12);
    // Setup each module's pointers to their submodules
}

Vfpga_hf__Syms::~Vfpga_hf__Syms() {
    // Tear down scopes
    // Tear down sub module instances
}
