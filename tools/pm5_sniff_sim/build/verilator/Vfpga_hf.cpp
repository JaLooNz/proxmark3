// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vfpga_hf__pch.h"

//============================================================
// Constructors

Vfpga_hf::Vfpga_hf(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vfpga_hf__Syms(contextp(), _vcname__, this)}
    , m_evalLoop{*this, /*convergeLimit:*/ 10000}
    , ck_1356meg{vlSymsp->TOP.ck_1356meg}
    , spck{vlSymsp->TOP.spck}
    , ncs{vlSymsp->TOP.ncs}
    , adc_d{vlSymsp->TOP.adc_d}
    , mosi{vlSymsp->TOP.mosi}
    , ssp_dout{vlSymsp->TOP.ssp_dout}
    , ce{vlSymsp->TOP.ce}
    , adc_d10{vlSymsp->TOP.adc_d10}
    , ssp_din{vlSymsp->TOP.ssp_din}
    , ssp_frame{vlSymsp->TOP.ssp_frame}
    , ssp_clk{vlSymsp->TOP.ssp_clk}
    , adc_clk{vlSymsp->TOP.adc_clk}
    , miso{vlSymsp->TOP.miso}
    , pwr_lo{vlSymsp->TOP.pwr_lo}
    , pwr_hi{vlSymsp->TOP.pwr_hi}
    , pwr_oe1{vlSymsp->TOP.pwr_oe1}
    , pwr_oe2{vlSymsp->TOP.pwr_oe2}
    , pwr_oe4{vlSymsp->TOP.pwr_oe4}
    , dbg{vlSymsp->TOP.dbg}
    , pwm_duty{vlSymsp->TOP.pwm_duty}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
}

Vfpga_hf::Vfpga_hf(const char* _vcname__)
    : Vfpga_hf(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vfpga_hf::~Vfpga_hf() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vfpga_hf___024root___eval_debug_assertions(Vfpga_hf___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___eval_static(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_initial(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD bool Vfpga_hf___024root___eval_stl(Vfpga_hf___024root* vlSelf, CData/*0:0*/ firstIteration);
void Vfpga_hf___024root___eval_sample(Vfpga_hf___024root* vlSelf);
bool Vfpga_hf___024root___eval_ico(Vfpga_hf___024root* vlSelf, CData/*0:0*/ firstIteration);
bool Vfpga_hf___024root___eval_act(Vfpga_hf___024root* vlSelf);
bool Vfpga_hf___024root___eval_inact(Vfpga_hf___024root* vlSelf);
bool Vfpga_hf___024root___eval_nba(Vfpga_hf___024root* vlSelf);
bool Vfpga_hf___024root___eval_obs(Vfpga_hf___024root* vlSelf);
bool Vfpga_hf___024root___eval_react(Vfpga_hf___024root* vlSelf);
void Vfpga_hf___024root___eval_postponed(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_final(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__stl(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__ico(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__act(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__nba(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__obs(Vfpga_hf___024root* vlSelf);
VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__react(Vfpga_hf___024root* vlSelf);

void Vfpga_hf::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vfpga_hf::eval_step\n"); );
    m_evalLoop.eval();
}

void Vfpga_hf::evalBegin() {
#ifdef VL_DEBUG
    // Debug assertions
    Vfpga_hf___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_deleter.deleteAll();
}

void Vfpga_hf::evalEnd() {
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vfpga_hf::evalStatic() {
    Vfpga_hf___024root___eval_static(&(vlSymsp->TOP));
}

void Vfpga_hf::evalInitial() {
    Vfpga_hf___024root___eval_initial(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalStl(bool firstIteration) {
    return Vfpga_hf___024root___eval_stl(&(vlSymsp->TOP), firstIteration);
}

void Vfpga_hf::evalSample() {
    Vfpga_hf___024root___eval_sample(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalIco(bool firstIteration) {
    return Vfpga_hf___024root___eval_ico(&(vlSymsp->TOP), firstIteration);
}

bool Vfpga_hf::evalAct() {
    return Vfpga_hf___024root___eval_act(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalInact() {
    return Vfpga_hf___024root___eval_inact(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalNba() {
    return Vfpga_hf___024root___eval_nba(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalObs() {
    return Vfpga_hf___024root___eval_obs(&(vlSymsp->TOP));
}

bool Vfpga_hf::evalReact() {
    return Vfpga_hf___024root___eval_react(&(vlSymsp->TOP));
}

void Vfpga_hf::evalPostponed() {
    Vfpga_hf___024root___eval_postponed(&(vlSymsp->TOP));
}

void Vfpga_hf::evalFinal() {
    Vfpga_hf___024root___eval_final(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersStl() {
    Vfpga_hf___024root___eval_dump_triggers__stl(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersIco() {
    Vfpga_hf___024root___eval_dump_triggers__ico(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersAct() {
    Vfpga_hf___024root___eval_dump_triggers__act(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersNba() {
    Vfpga_hf___024root___eval_dump_triggers__nba(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersObs() {
    Vfpga_hf___024root___eval_dump_triggers__obs(&(vlSymsp->TOP));
}

VL_ATTR_COLD void Vfpga_hf::dumpTriggersReact() {
    Vfpga_hf___024root___eval_dump_triggers__react(&(vlSymsp->TOP));
}

//============================================================
// Events and timing
bool Vfpga_hf::eventsPending() { return false; }

uint64_t Vfpga_hf::nextTimeSlot() {
    VL_FATAL_MT(__FILE__, __LINE__, "", "No delays in the design");
    return 0;
}

//============================================================
// Utilities

const char* Vfpga_hf::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

VL_ATTR_COLD void Vfpga_hf::final() {
    contextp()->executingFinal(true);
    evalFinal();
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vfpga_hf::hierName() const { return vlSymsp->name(); }
const char* Vfpga_hf::modelName() const { return "Vfpga_hf"; }
unsigned Vfpga_hf::threads() const { return 1; }
void Vfpga_hf::prepareClone() const { contextp()->prepareClone(); }
void Vfpga_hf::atClone() const {
    contextp()->threadPoolpOnClone();
}
