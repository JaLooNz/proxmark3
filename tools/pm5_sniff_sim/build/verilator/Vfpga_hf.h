// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Primary model header
//
// This header should be included by all source files instantiating the design.
// The class here is then constructed to instantiate the design.
// See the Verilator manual for examples.

#ifndef VERILATED_VFPGA_HF_H_
#define VERILATED_VFPGA_HF_H_  // guard

#include "verilated.h"

class Vfpga_hf__Syms;
class Vfpga_hf___024root;

// This class is the main interface to the Verilated model
class alignas(VL_CACHE_LINE_BYTES) Vfpga_hf VL_NOT_FINAL : public VerilatedModel {
    friend class Vfpga_hf__Syms;
  private:
    // Symbol table holding complete model state (owned by this class)
    Vfpga_hf__Syms* const vlSymsp;
    // Evaluation loop
    VerilatedEvalLoop m_evalLoop;

  public:

    // CONSTEXPR CAPABILITIES
    // Verilated with --trace?
    static constexpr bool traceCapable = false;

    // PORTS
    // The application code writes and reads these signals to
    // propagate new values into/out from the Verilated model.
    VL_IN8(&ck_1356meg,0,0);
    VL_IN8(&spck,0,0);
    VL_IN8(&ncs,0,0);
    VL_IN8(&adc_d,7,0);
    VL_IN8(&mosi,0,0);
    VL_IN8(&ssp_dout,0,0);
    VL_IN8(&ce,0,0);
    VL_IN16(&adc_d10,9,0);
    VL_OUT8(&ssp_din,0,0);
    VL_OUT8(&ssp_frame,0,0);
    VL_OUT8(&ssp_clk,0,0);
    VL_OUT8(&adc_clk,0,0);
    VL_OUT8(&miso,0,0);
    VL_OUT8(&pwr_lo,0,0);
    VL_OUT8(&pwr_hi,0,0);
    VL_OUT8(&pwr_oe1,0,0);
    VL_OUT8(&pwr_oe2,0,0);
    VL_OUT8(&pwr_oe4,0,0);
    VL_OUT8(&dbg,0,0);
    VL_OUT16(&pwm_duty,11,0);

    // CELLS
    // Public to allow access to /* verilator public */ items.
    // Otherwise the application code can consider these internals.

    // Root instance pointer to allow access to model internals,
    // including inlined /* verilator public_flat_* */ items.
    Vfpga_hf___024root* const rootp;

    // CONSTRUCTORS
    /// Construct the model; called by application code
    /// If contextp is null, then the model will use the default global context
    /// If name is "", then makes a wrapper with a
    /// single model invisible with respect to DPI scope names.
    explicit Vfpga_hf(VerilatedContext* contextp, const char* name = "TOP");
    explicit Vfpga_hf(const char* name = "TOP");
    /// Destroy the model; called (often implicitly) by application code
    virtual ~Vfpga_hf();
  private:
    VL_UNCOPYABLE(Vfpga_hf);  ///< Copying not allowed

  public:
    // API METHODS
    /// Evaluate the model.  Application must call when inputs change.
    void eval() { eval_step(); }
    /// Evaluate when calling multiple units/models per time step.
    void eval_step();
    /// Evaluate at end of a timestep for tracing, when using eval_step().
    /// Application must call after all eval() and before time changes.
    void eval_end_step() {}
    /// Simulation complete, run final blocks.  Application must call on completion.
    void final();
    /// Are there scheduled events to handle?
    bool eventsPending();
    /// Returns time at next time slot. Aborts if !eventsPending()
    uint64_t nextTimeSlot();
    /// Trace signals in the model; called by application code
    void trace(VerilatedTraceBaseC* tfp, int levels, int options = 0) { contextp()->trace(tfp, levels, options); }
    /// Retrieve name of this model instance (as passed to constructor).
    const char* name() const;

    // Abstract methods from VerilatedModel
    const char* hierName() const override final;
    const char* modelName() const override final;
    unsigned threads() const override final;
    /// Prepare for cloning the model at the process level (e.g. fork in Linux)
    /// Release necessary resources. Called before cloning.
    void prepareClone() const;
    /// Re-init after cloning the model at the process level (e.g. fork in Linux)
    /// Re-allocate necessary resources. Called after cloning.
    void atClone() const;
  private:

    // Internal functions - the model's evaluation entry points
    void evalBegin() override final;
    void evalEnd() override final;
    void evalStatic() override final;
    void evalInitial() override final;
    bool evalStl(bool firstIteration) override final;
    void evalSample() override final;
    bool evalIco(bool firstIteration) override final;
    bool evalAct() override final;
    bool evalInact() override final;
    bool evalNba() override final;
    bool evalObs() override final;
    bool evalReact() override final;
    void evalPostponed() override final;
    void evalFinal() override final;
    void dumpTriggersStl() override final;
    void dumpTriggersIco() override final;
    void dumpTriggersAct() override final;
    void dumpTriggersNba() override final;
    void dumpTriggersObs() override final;
    void dumpTriggersReact() override final;

    // Internal functions - trace registration
    void traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options);
};

#endif  // guard
