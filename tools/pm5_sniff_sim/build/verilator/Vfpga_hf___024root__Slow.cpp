// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfpga_hf.h for the primary calling header

#include "Vfpga_hf__pch.h"

void Vfpga_hf___024root___ctor_var_reset(Vfpga_hf___024root* vlSelf);

Vfpga_hf___024root::Vfpga_hf___024root(Vfpga_hf__Syms* symsp, const char* namep)
 {
    vlSymsp = symsp;
    vlNamep = strdup(namep);
    // Reset structure values
    Vfpga_hf___024root___ctor_var_reset(this);
}

Vfpga_hf___024root::~Vfpga_hf___024root() {
    VL_DO_DANGLING(std::free(const_cast<char*>(vlNamep)), vlNamep);
}
