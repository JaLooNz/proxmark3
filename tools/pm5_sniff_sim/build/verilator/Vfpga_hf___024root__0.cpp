// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfpga_hf.h for the primary calling header

#include "Vfpga_hf__pch.h"

void Vfpga_hf___024root___eval_sample(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_sample\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG
bool Vfpga_hf___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in);
void Vfpga_hf___024root___ico_sequent__TOP__1(Vfpga_hf___024root* vlSelf);

bool Vfpga_hf___024root___eval_ico(Vfpga_hf___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_ico\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VicoExecute;
    // Body
    vlSelfRef.__VicoTriggered[1U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VicoTriggered[1U]) 
                                     | (IData)((IData)(firstIteration)));
    {
        // Inlined CFunc: _eval_triggers_vec__ico
        vlSelfRef.__VicoTriggered[0U] = (QData)((IData)(
                                                        (((((((IData)(vlSelfRef.adc_d10) 
                                                              != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__adc_d10__0)) 
                                                             << 3U) 
                                                            | (((IData)(vlSelfRef.ce) 
                                                                != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ce__0)) 
                                                               << 2U)) 
                                                           | ((((IData)(vlSelfRef.ssp_dout) 
                                                                != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ssp_dout__0)) 
                                                               << 1U) 
                                                              | ((IData)(vlSelfRef.mosi) 
                                                                 != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__mosi__0)))) 
                                                          << 4U) 
                                                         | (((((IData)(vlSelfRef.adc_d) 
                                                               != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__adc_d__0)) 
                                                              << 3U) 
                                                             | (((IData)(vlSelfRef.ncs) 
                                                                 != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ncs__0)) 
                                                                << 2U)) 
                                                            | ((((IData)(vlSelfRef.spck) 
                                                                 != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__spck__0)) 
                                                                << 1U) 
                                                               | ((IData)(vlSelfRef.ck_1356meg) 
                                                                  != (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__0)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__0 
            = vlSelfRef.ck_1356meg;
        vlSelfRef.__Vtrigprevexpr___TOP__spck__0 = vlSelfRef.spck;
        vlSelfRef.__Vtrigprevexpr___TOP__ncs__0 = vlSelfRef.ncs;
        vlSelfRef.__Vtrigprevexpr___TOP__adc_d__0 = vlSelfRef.adc_d;
        vlSelfRef.__Vtrigprevexpr___TOP__mosi__0 = vlSelfRef.mosi;
        vlSelfRef.__Vtrigprevexpr___TOP__ssp_dout__0 
            = vlSelfRef.ssp_dout;
        vlSelfRef.__Vtrigprevexpr___TOP__ce__0 = vlSelfRef.ce;
        vlSelfRef.__Vtrigprevexpr___TOP__adc_d10__0 
            = vlSelfRef.adc_d10;
        if (VL_UNLIKELY(((1U & (~ (IData)(vlSelfRef.__VicoDidInit)))))) {
            vlSelfRef.__VicoDidInit = 1U;
            vlSelfRef.__VicoTriggered[0U] = (1ULL | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (2ULL | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (4ULL | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (8ULL | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (0x0000000000000010ULL 
                                             | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (0x0000000000000020ULL 
                                             | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (0x0000000000000040ULL 
                                             | vlSelfRef.__VicoTriggered[0U]);
            vlSelfRef.__VicoTriggered[0U] = (0x0000000000000080ULL 
                                             | vlSelfRef.__VicoTriggered[0U]);
        }
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vfpga_hf___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
    }
#endif
    __VicoExecute = Vfpga_hf___024root___trigger_anySet__ico(vlSelfRef.__VicoTriggered);
    if (__VicoExecute) {
        {
            // Inlined CFunc: _eval_body__ico
            if ((1ULL & vlSelfRef.__VicoTriggered[0U])) {
                {
                    // Inlined CFunc: _ico_sequent__TOP__0
                    vlSelfRef.adc_clk = vlSelfRef.ck_1356meg;
                }
            }
            if ((0x0000000000000040ULL & vlSelfRef.__VicoTriggered[0U])) {
                Vfpga_hf___024root___ico_sequent__TOP__1(vlSelf);
            }
        }
    }
    return (__VicoExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
void Vfpga_hf___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in);

bool Vfpga_hf___024root___eval_act(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_act\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((((~ (IData)(vlSelfRef.ck_1356meg)) 
                                                            & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__1)) 
                                                           << 3U) 
                                                          | (((IData)(vlSelfRef.ck_1356meg) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__1))) 
                                                             << 2U)) 
                                                         | ((((IData)(vlSelfRef.ncs) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__ncs__1))) 
                                                             << 1U) 
                                                            | ((IData)(vlSelfRef.spck) 
                                                               & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__spck__1)))))));
        vlSelfRef.__Vtrigprevexpr___TOP__spck__1 = vlSelfRef.spck;
        vlSelfRef.__Vtrigprevexpr___TOP__ncs__1 = vlSelfRef.ncs;
        vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__1 
            = vlSelfRef.ck_1356meg;
    }
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vfpga_hf___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vfpga_hf___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    return (0U);
}

bool Vfpga_hf___024root___eval_inact(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_inact\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vfpga_hf___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);
void Vfpga_hf___024root___nba_sequent__TOP__0(Vfpga_hf___024root* vlSelf);
void Vfpga_hf___024root___nba_comb__TOP__0(Vfpga_hf___024root* vlSelf);
void Vfpga_hf___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out);

bool Vfpga_hf___024root___eval_nba(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_nba\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vfpga_hf___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_body__nba
            if ((4ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vfpga_hf___024root___nba_sequent__TOP__0(vlSelf);
            }
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    vlSelfRef.__Vdly__fpga_hf__DOT__shift_reg_0 
                        = vlSelfRef.fpga_hf__DOT__shift_reg;
                    if (((~ (IData)(vlSelfRef.ncs)) 
                         & (IData)(vlSelfRef.ce))) {
                        vlSelfRef.__Vdly__fpga_hf__DOT__shift_reg_0 
                            = ((0x0000fffeU & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                               << 1U)) 
                               | (IData)(vlSelfRef.mosi));
                    }
                }
            }
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__2
                    if (vlSelfRef.ce) {
                        if ((1U != (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                                   >> 0x0cU)))) {
                            if ((3U != (0x0000000fU 
                                        & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                           >> 0x0cU)))) {
                                if ((4U != (0x0000000fU 
                                            & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                               >> 0x0cU)))) {
                                    if ((0x0aU == (0x0000000fU 
                                                   & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                                      >> 0x0cU)))) {
                                        vlSelfRef.fpga_hf__DOT__sc_toggle 
                                            = (1U & 
                                               (~ (IData)(vlSelfRef.fpga_hf__DOT__sc_toggle)));
                                        vlSelfRef.fpga_hf__DOT__sc_rate_rdr 
                                            = (3U & 
                                               ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                                >> 2U));
                                        vlSelfRef.fpga_hf__DOT__sc_rate_tag 
                                            = (3U & (IData)(vlSelfRef.fpga_hf__DOT__shift_reg));
                                    }
                                }
                                if ((4U == (0x0000000fU 
                                            & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                               >> 0x0cU)))) {
                                    vlSelfRef.pwm_duty 
                                        = (0x00000fffU 
                                           & (IData)(vlSelfRef.fpga_hf__DOT__shift_reg));
                                }
                            }
                            if ((3U == (0x0000000fU 
                                        & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                           >> 0x0cU)))) {
                                vlSelfRef.fpga_hf__DOT__threshold_high 
                                    = (0x0000003fU 
                                       & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                          >> 6U));
                                vlSelfRef.fpga_hf__DOT__threshold 
                                    = (0x0000003fU 
                                       & (IData)(vlSelfRef.fpga_hf__DOT__shift_reg));
                            }
                        }
                        if ((1U == (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__shift_reg) 
                                                   >> 0x0cU)))) {
                            vlSelfRef.fpga_hf__DOT__conf_word 
                                = (0x000001ffU & (IData)(vlSelfRef.fpga_hf__DOT__shift_reg));
                        }
                        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff 
                            = (0x0180U == (0x01c0U 
                                           & (IData)(vlSelfRef.fpga_hf__DOT__conf_word)));
                    } else {
                        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff = 0U;
                    }
                    vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable 
                        = ((IData)(vlSelfRef.fpga_hf__DOT__conf_word) 
                           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
                }
            }
            if ((8ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__3
                    vlSelfRef.fpga_hf__DOT__adc_half 
                        = vlSelfRef.adc_d10;
                }
            }
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__4
                    vlSelfRef.fpga_hf__DOT__shift_reg 
                        = vlSelfRef.__Vdly__fpga_hf__DOT__shift_reg_0;
                }
            }
            if ((6ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vfpga_hf___024root___nba_comb__TOP__0(vlSelf);
            }
        }
        Vfpga_hf___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

bool Vfpga_hf___024root___eval_obs(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_obs\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

bool Vfpga_hf___024root___eval_react(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_react\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    return (0U);
}

void Vfpga_hf___024root___eval_postponed(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_postponed\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vfpga_hf___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___trigger_anySet__ico\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((2U > n));
    return (0U);
}

void Vfpga_hf___024root___ico_sequent__TOP__1(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___ico_sequent__TOP__1\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff 
        = ((IData)(vlSelfRef.ce) & (0x0180U == (0x01c0U 
                                                & (IData)(vlSelfRef.fpga_hf__DOT__conf_word))));
    vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable 
        = ((IData)(vlSelfRef.fpga_hf__DOT__conf_word) 
           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                  | (0U 
                                                     != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) 
                                                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_push = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on) 
         & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rdr)) 
            & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go)) 
               & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt)) 
                  & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false)) 
                     & ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))
                         ? ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
                            & ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)) 
                               & (0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))))
                         : ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph)) 
                            & ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)) 
                               & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                  == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))))))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on) 
         & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age) 
                >> 0x0000000eU)) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                                    >> 1U)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_new = ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy)) 
                                                 & ((~ 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step) 
                                                      >> 0x0000000bU)) 
                                                    & ((0x0018U 
                                                        < 
                                                        (0x000007ffU 
                                                         & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step))) 
                                                       & (((0x000007ffU 
                                                            & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step)) 
                                                           > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_min)) 
                                                          & (0U 
                                                             == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait))))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_card) 
                                                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start = 
        ((~ ((~ (IData)(((0U == (0x0001ff00U & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl)) 
                         & ((0x000000ffU & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl) 
                            < (0x000000ffU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak) 
                                              >> 2U)))))) 
             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy))) 
         & ((0U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
             ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_start)
             : ((0xffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold)) 
                & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg) 
                   & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip)
                        ? (IData)(((0x03fcU == (0x03fcU 
                                                & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x))) 
                                   & (0x13U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))))
                        : ((0x0eU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_run)) 
                           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above))) 
                      | ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f) 
                            & ((0x0000003fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb)) 
                               & ((0x0eU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf)) 
                                  & (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                          >> 0x0000000aU)) 
                                      & ((0x0000001fU 
                                          & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                             >> 5U)) 
                                         >= (IData)(vlSelfRef.fpga_hf__DOT__threshold))) 
                                     | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq) 
                                        >> 4U)))))))))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute_q));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start) 
                                                    & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                                                       & (0U 
                                                          == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_back 
        = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip) 
            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src)) 
           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp));
}

bool Vfpga_hf___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

extern const VlWide<34>/*1087:0*/ Vfpga_hf__ConstPool__CONST_0;
extern const VlUnpacked<CData/*3:0*/, 17> Vfpga_hf__ConstPool__TABLE_0;

void Vfpga_hf___024root___nba_sequent__TOP__0(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___nba_sequent__TOP__0\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    SData/*10:0*/ fpga_hf__DOT__demod__DOT__rd_dx;
    fpga_hf__DOT__demod__DOT__rd_dx = 0;
    SData/*15:0*/ fpga_hf__DOT__demod__DOT__iq_w_i;
    fpga_hf__DOT__demod__DOT__iq_w_i = 0;
    SData/*15:0*/ fpga_hf__DOT__demod__DOT__iq_w_q;
    fpga_hf__DOT__demod__DOT__iq_w_q = 0;
    IData/*16:0*/ fpga_hf__DOT__demod__DOT__iq_pk_a;
    fpga_hf__DOT__demod__DOT__iq_pk_a = 0;
    IData/*16:0*/ fpga_hf__DOT__demod__DOT__iq_pk;
    fpga_hf__DOT__demod__DOT__iq_pk = 0;
    SData/*15:0*/ fpga_hf__DOT__demod__DOT__hb_i;
    fpga_hf__DOT__demod__DOT__hb_i = 0;
    SData/*15:0*/ fpga_hf__DOT__demod__DOT__hb_q;
    fpga_hf__DOT__demod__DOT__hb_q = 0;
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__hp_wi;
    fpga_hf__DOT__demod__DOT__hp_wi = 0;
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__hp_wq;
    fpga_hf__DOT__demod__DOT__hp_wq = 0;
    SData/*10:0*/ fpga_hf__DOT__demod__DOT__hp_s;
    fpga_hf__DOT__demod__DOT__hp_s = 0;
    SData/*13:0*/ fpga_hf__DOT__demod__DOT__hp_d;
    fpga_hf__DOT__demod__DOT__hp_d = 0;
    CData/*3:0*/ fpga_hf__DOT__demod__DOT__rd_ph;
    fpga_hf__DOT__demod__DOT__rd_ph = 0;
    CData/*0:0*/ __Vdfg_Regularize_204;
    __Vdfg_Regularize_204 = 0;
    CData/*5:0*/ __Vdfg_Regularize_207;
    __Vdfg_Regularize_207 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__c_bits_13;
    __Vdly__fpga_hf__DOT__c_bits_13 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__flite__DOT__div_14;
    __Vdly__fpga_hf__DOT__flite__DOT__div_14 = 0;
    SData/*15:0*/ __Vdly__fpga_hf__DOT__flite__DOT__tot_15;
    __Vdly__fpga_hf__DOT__flite__DOT__tot_15 = 0;
    CData/*7:0*/ __Vdly__fpga_hf__DOT__flite__DOT__wp_22;
    __Vdly__fpga_hf__DOT__flite__DOT__wp_22 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__flite__DOT__ok2_23;
    __Vdly__fpga_hf__DOT__flite__DOT__ok2_23 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__flite__DOT__ok4_24;
    __Vdly__fpga_hf__DOT__flite__DOT__ok4_24 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__flite__DOT__iv2_27;
    __Vdly__fpga_hf__DOT__flite__DOT__iv2_27 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__flite__DOT__iv4_28;
    __Vdly__fpga_hf__DOT__flite__DOT__iv4_28 = 0;
    SData/*12:0*/ __Vdly__fpga_hf__DOT__flite__DOT__pk2_29;
    __Vdly__fpga_hf__DOT__flite__DOT__pk2_29 = 0;
    SData/*12:0*/ __Vdly__fpga_hf__DOT__flite__DOT__pk4_30;
    __Vdly__fpga_hf__DOT__flite__DOT__pk4_30 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__flite__DOT__tmr_36;
    __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__flite__DOT__half_41;
    __Vdly__fpga_hf__DOT__flite__DOT__half_41 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__flite__DOT__got_46;
    __Vdly__fpga_hf__DOT__flite__DOT__got_46 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__flite__DOT__loud_51;
    __Vdly__fpga_hf__DOT__flite__DOT__loud_51 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__flite__DOT__run_52;
    __Vdly__fpga_hf__DOT__flite__DOT__run_52 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__flite__DOT__vote_53;
    __Vdly__fpga_hf__DOT__flite__DOT__vote_53 = 0;
    QData/*39:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__x_in_60;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_in_60 = 0;
    SData/*11:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__x_sum_62;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_sum_62 = 0;
    CData/*7:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__x_wp_63;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_wp_63 = 0;
    SData/*12:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_fade_67;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_fade_67 = 0;
    SData/*11:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68 = 0;
    SData/*10:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_idle_69;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_idle_69 = 0;
    SData/*11:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72 = 0;
    CData/*7:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_low_73;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_low_73 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_rail_74;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_rail_74 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_arun_79;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_arun_79 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80 = 0;
    SData/*11:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82 = 0;
    SData/*11:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__f_wait_92;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_wait_92 = 0;
    SData/*13:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__f_idle_94;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_idle_94 = 0;
    SData/*10:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95 = 0;
    SData/*8:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102 = 0;
    SData/*8:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_sh_103;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_sh_103 = 0;
    SData/*10:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = 0;
    SData/*9:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_sh_106;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_sh_106 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__rt_110;
    __Vdly__fpga_hf__DOT__sniff__DOT__rt_110 = 0;
    SData/*10:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114 = 0;
    SData/*12:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__b_wait_115;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_wait_115 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118 = 0;
    CData/*6:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__pin_all_123;
    __Vdly__fpga_hf__DOT__sniff__DOT__pin_all_123 = 0;
    SData/*15:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130 = 0;
    SData/*15:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__q_amp_131;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_amp_131 = 0;
    CData/*7:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__a_lv_132;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_lv_132 = 0;
    SData/*15:0*/ __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134;
    __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_tick_140;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_tick_140 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_qs_147;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_qs_147 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_rr_149;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_rr_149 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150 = 0;
    CData/*5:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151 = 0;
    SData/*8:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153 = 0;
    SData/*9:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157 = 0;
    SData/*9:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = 0;
    CData/*6:0*/ __Vdly__fpga_hf__DOT__demod__DOT__negedge_cnt_167;
    __Vdly__fpga_hf__DOT__demod__DOT__negedge_cnt_167 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_dip_deep_171;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_dip_deep_171 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172 = 0;
    CData/*7:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_mag_190;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_mag_190 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_dip_191;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_dip_191 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_tq_192;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_tq_192 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194 = 0;
    IData/*16:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195 = 0;
    IData/*16:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205 = 0;
    CData/*0:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208;
    __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215 = 0;
    CData/*1:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219 = 0;
    IData/*31:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_hist_222;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_hist_222 = 0;
    CData/*2:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227 = 0;
    CData/*4:0*/ __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__reader_data_229;
    __Vdly__fpga_hf__DOT__demod__DOT__reader_data_229 = 0;
    CData/*3:0*/ __Vdly__fpga_hf__DOT__demod__DOT__tag_data_230;
    __Vdly__fpga_hf__DOT__demod__DOT__tag_data_230 = 0;
    SData/*15:0*/ __Vdly_Val__fpga_hf__DOT__flite__DOT__ml_231;
    __Vdly_Val__fpga_hf__DOT__flite__DOT__ml_231 = 0;
    CData/*7:0*/ __Vdly_Dim0__fpga_hf__DOT__flite__DOT__ml_232;
    __Vdly_Dim0__fpga_hf__DOT__flite__DOT__ml_232 = 0;
    CData/*0:0*/ __Vdly_Set__fpga_hf__DOT__flite__DOT__ml_233;
    __Vdly_Set__fpga_hf__DOT__flite__DOT__ml_233 = 0;
    SData/*11:0*/ __Vdly_Val__fpga_hf__DOT__sniff__DOT__x_ram_234;
    __Vdly_Val__fpga_hf__DOT__sniff__DOT__x_ram_234 = 0;
    CData/*7:0*/ __Vdly_Dim0__fpga_hf__DOT__sniff__DOT__x_ram_235;
    __Vdly_Dim0__fpga_hf__DOT__sniff__DOT__x_ram_235 = 0;
    SData/*13:0*/ __Vdly_Val__fpga_hf__DOT__demod__DOT__hp_ring_237;
    __Vdly_Val__fpga_hf__DOT__demod__DOT__hp_ring_237 = 0;
    CData/*3:0*/ __Vdly_Dim0__fpga_hf__DOT__demod__DOT__hp_ring_238;
    __Vdly_Dim0__fpga_hf__DOT__demod__DOT__hp_ring_238 = 0;
    CData/*0:0*/ __Vdly_Set__fpga_hf__DOT__demod__DOT__hp_ring_239;
    __Vdly_Set__fpga_hf__DOT__demod__DOT__hp_ring_239 = 0;
    IData/*31:0*/ __Vtemp_1;
    // Body
    __Vdly__fpga_hf__DOT__sniff__DOT__a_fade_67 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fade;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_wp_63 = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_tick_140 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick;
    __Vdly__fpga_hf__DOT__sniff__DOT__rt_110 = vlSelfRef.fpga_hf__DOT__sniff__DOT__rt;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_qs_147 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_wait_115 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait;
    __Vdly__fpga_hf__DOT__flite__DOT__div_14 = vlSelfRef.fpga_hf__DOT__flite__DOT__div;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_arun_79 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun;
    __Vdly__fpga_hf__DOT__flite__DOT__wp_22 = vlSelfRef.fpga_hf__DOT__flite__DOT__wp;
    __Vdly__fpga_hf__DOT__flite__DOT__tot_15 = vlSelfRef.fpga_hf__DOT__flite__DOT__tot;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_idle_69 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_in_60 = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_sum_62 = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_lv_132 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_lv;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w;
    __Vdly__fpga_hf__DOT__sniff__DOT__pin_all_123 = vlSelfRef.fpga_hf__DOT__sniff__DOT__pin_all;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_hist_222 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist;
    __Vdly_Set__fpga_hf__DOT__flite__DOT__ml_233 = 0U;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since;
    __Vdly__fpga_hf__DOT__demod__DOT__tag_data_230 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__tag_data;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_low_73 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_idle_94 = vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_peak;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_rail_74 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_rail;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130 = vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw;
    __Vdly__fpga_hf__DOT__demod__DOT__reader_data_229 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__reader_data;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_sh_106 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state;
    __Vdly__fpga_hf__DOT__flite__DOT__iv2_27 = vlSelfRef.fpga_hf__DOT__flite__DOT__iv2;
    __Vdly__fpga_hf__DOT__flite__DOT__iv4_28 = vlSelfRef.fpga_hf__DOT__flite__DOT__iv4;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits;
    __Vdly__fpga_hf__DOT__flite__DOT__ok2_23 = vlSelfRef.fpga_hf__DOT__flite__DOT__ok2;
    __Vdly__fpga_hf__DOT__flite__DOT__ok4_24 = vlSelfRef.fpga_hf__DOT__flite__DOT__ok4;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 
        = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101 
        = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_sh_103 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh;
    __Vdly__fpga_hf__DOT__flite__DOT__pk2_29 = vlSelfRef.fpga_hf__DOT__flite__DOT__pk2;
    __Vdly__fpga_hf__DOT__flite__DOT__pk4_30 = vlSelfRef.fpga_hf__DOT__flite__DOT__pk4;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127 = vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_norm;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet;
    __Vdly__fpga_hf__DOT__flite__DOT__loud_51 = vlSelfRef.fpga_hf__DOT__flite__DOT__loud;
    __Vdly__fpga_hf__DOT__flite__DOT__got_46 = vlSelfRef.fpga_hf__DOT__flite__DOT__got;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126 = vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet;
    __Vdly__fpga_hf__DOT__flite__DOT__half_41 = vlSelfRef.fpga_hf__DOT__flite__DOT__half;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81 = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128 = vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_n;
    __Vdly__fpga_hf__DOT__demod__DOT__negedge_cnt_167 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt;
    __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114 = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done;
    __Vdly__fpga_hf__DOT__flite__DOT__run_52 = vlSelfRef.fpga_hf__DOT__flite__DOT__run;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_wait_92 = vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_mag_190 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_mag;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_amp_131 = vlSelfRef.fpga_hf__DOT__sniff__DOT__q_amp;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_dip_191 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_tq_192 = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180 = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_dip_deep_171 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep;
    __Vdly_Set__fpga_hf__DOT__demod__DOT__hp_ring_239 = 0U;
    __Vdly__fpga_hf__DOT__c_bits_13 = vlSelfRef.fpga_hf__DOT__c_bits;
    __Vdly__fpga_hf__DOT__flite__DOT__vote_53 = vlSelfRef.fpga_hf__DOT__flite__DOT__vote;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_rr_149 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_j;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w;
    __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 = vlSelfRef.fpga_hf__DOT__flite__DOT__tmr;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ci;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_cq;
    __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125 = vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip;
    __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95 = vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197 = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194 = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans;
    __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208 = vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc;
    __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195 = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119 = vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121 = vlSelfRef.fpga_hf__DOT__sniff__DOT__u_bit;
    __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118 = vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run;
    __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157 = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt;
    __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c;
    __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134 = vlSelfRef.fpga_hf__DOT__sniff__DOT__to_arm;
    __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129 = vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd;
    __Vdly__fpga_hf__DOT__sniff__DOT__a_fade_67 = (0x00001fffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fade)));
    __Vdly__fpga_hf__DOT__sniff__DOT__x_wp_63 = (0x000000ffU 
                                                 & ((IData)(1U) 
                                                    + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp)));
    __Vdly__fpga_hf__DOT__demod__DOT__rd_tick_140 = 
        (0x0000003fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick)));
    __Vdly__fpga_hf__DOT__sniff__DOT__rt_110 = ((0x0000001eU 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rt) 
                                                    << 1U)) 
                                                | (IData)(vlSelfRef.fpga_hf__DOT__sc_toggle));
    __Vdly__fpga_hf__DOT__demod__DOT__rd_qs_147 = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sw0)
                                                    ? 0U
                                                    : 
                                                   (0x0000003fU 
                                                    & ((0x0000003fU 
                                                        == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs))
                                                        ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs)
                                                        : 
                                                       ((IData)(1U) 
                                                        + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs)))));
    __Vdly__fpga_hf__DOT__sniff__DOT__b_wait_115 = 
        ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done)
          ? (0x00001fffU & ((0x00001000U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait))
                             ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait)
                             : ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait))))
          : 0U);
    __Vdly__fpga_hf__DOT__flite__DOT__div_14 = (3U 
                                                & ((IData)(1U) 
                                                   + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div)));
    if (vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
    } else {
        if ((0x0bU != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85 
                = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held)));
        }
        if ((1U & (~ (0x0000003fU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82 
                = (0x0000003fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since)));
        }
        if (((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw) 
               != (1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                         >> 0x0cU))) & (0x14U > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since))) 
             & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81 
                = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
        }
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__b_arun_79 = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_again)
                                                    ? 
                                                   (7U 
                                                    & ((IData)(1U) 
                                                       + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun)))
                                                    : 0U);
    __Vdly__fpga_hf__DOT__flite__DOT__tot_15 = (0x0000ffffU 
                                                & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tot) 
                                                   + (IData)(vlSelfRef.fpga_hf__DOT__adc_half)));
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_again) 
         & (5U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80 = 0x30U;
    } else if ((0U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80 
            = (0x0000003fU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick) 
                              - (IData)(1U)));
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__b_idle_69 = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_step)
                                                    ? 0U
                                                    : 
                                                   (0x000007ffU 
                                                    & ((0x000007ffU 
                                                        == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle))
                                                        ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle)
                                                        : 
                                                       ((IData)(1U) 
                                                        + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle)))));
    __Vdly_Val__fpga_hf__DOT__sniff__DOT__x_ram_234 
        = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum;
    __Vdly_Dim0__fpga_hf__DOT__sniff__DOT__x_ram_235 
        = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp;
    __Vdly__fpga_hf__DOT__sniff__DOT__x_in_60 = (((QData)((IData)(
                                                                  (0x3fffffffU 
                                                                   & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in)))) 
                                                  << 0x0000000aU) 
                                                 | (QData)((IData)(vlSelfRef.fpga_hf__DOT__adc_half)));
    if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free) 
                  | (0U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick)))))) {
        if (vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn) {
            __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88 = 0U;
        } else if ((0x0bU != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88 
                = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held)));
        }
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_run = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cand) 
                                                  & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn)))
                                                  ? 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_run)))
                                                  : 0U);
    __Vdly__fpga_hf__DOT__sniff__DOT__x_sum_62 = (0x00000fffU 
                                                  & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum) 
                                                      + 
                                                      (0x000003ffU 
                                                       & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in))) 
                                                     - (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_old)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_run = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cand) 
                                                  & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn)))
                                                  ? 
                                                 (7U 
                                                  & ((IData)(1U) 
                                                     + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_run)))
                                                  : 0U);
    if ((0U == (7U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_lv_132 
            = ((0x000000feU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_lv) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_level));
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_s848 = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ev848) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_s848 = 1U;
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__pin_all_123 = 
        (((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
          | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__pin_all)) 
         & (~ (0U != (0x000000ffU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_now) 
                                     >> 4U)))));
    __Vdly__fpga_hf__DOT__demod__DOT__rd_hist_222 = 
        ((vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist 
          << 1U) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah));
    if ((1U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))) {
        __Vdly_Val__fpga_hf__DOT__flite__DOT__ml_231 
            = vlSelfRef.fpga_hf__DOT__flite__DOT__now;
        __Vdly_Dim0__fpga_hf__DOT__flite__DOT__ml_232 
            = vlSelfRef.fpga_hf__DOT__flite__DOT__wp;
        __Vdly_Set__fpga_hf__DOT__flite__DOT__ml_233 = 1U;
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
         > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
    } else if ((0x00001fffU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fade))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68 
            = (0x00000fffU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak) 
                              - (0x000001ffU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak) 
                                                >> 3U))));
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn) 
         | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_again) 
            & (5U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun))))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
    } else {
        if ((1U & (~ (0x0000003fU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84 
                = (0x0000003fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since)));
        }
        if (((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw) 
               != (1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                         >> 0x0cU))) & (0x14U > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since))) 
             & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83 
                = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
        }
    }
    if ((0U == (0x0000000fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        __Vdly__fpga_hf__DOT__demod__DOT__tag_data_230 
            = ((0x0000000eU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_data) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iqbit));
        vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_106 
            = ((0x0000000eU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_106) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level));
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__a_low_73 = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s) 
                                                   | (0xc8U 
                                                      == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low)))
                                                   ? 0U
                                                   : 
                                                  (0x000000ffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low))));
    __Vdly__fpga_hf__DOT__sniff__DOT__f_idle_94 = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)
                                                    ? 0U
                                                    : 
                                                   (0x00003fffU 
                                                    & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy) 
                                                        | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle) 
                                                           >> 0x0000000dU))
                                                        ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle)
                                                        : 
                                                       ((IData)(1U) 
                                                        + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_run = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above)
                                                   ? 
                                                  ((0x0fU 
                                                    == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_run))
                                                    ? 0x0000000fU
                                                    : 
                                                   (0x0000000fU 
                                                    & ((IData)(1U) 
                                                       + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_run))))
                                                   : 0U);
    if ((0x000007ffU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70 = 0U;
    } else if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_peak))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs;
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__a_rail_74 = (
                                                   (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s)) 
                                                   & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_rail) 
                                                      | (0x000000ffU 
                                                         == 
                                                         (0x000000ffU 
                                                          & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_now) 
                                                             >> 4U)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sw0) 
                                                  & (~ 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs) 
                                                      >> 5U)))
                                                  ? 0U
                                                  : 
                                                 (0x000000ffU 
                                                  & ((0x000000ffU 
                                                      == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo))
                                                      ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo)
                                                      : 
                                                     ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo)))));
    if (vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level) {
        if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet) 
                      >> 8U)))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet 
                = (0x000001ffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet)));
        }
    } else {
        vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet = 0U;
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f)
                                                    ? 
                                                   ((0x0fU 
                                                     == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf))
                                                     ? 0x0000000fU
                                                     : 
                                                    (0x0000000fU 
                                                     & ((IData)(1U) 
                                                        + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf))))
                                                    : 0U);
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cap = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s)) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cap) 
                                                    | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_rail) 
                                                       & (0x2cU 
                                                          == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low)))));
    if ((1U & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff)) 
               | (0xc8U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low))))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71 = 1U;
    } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71 
            = (1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw)));
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_card = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy) 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_card) 
                                                     | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
                                                        & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same) 
                                                           >> 0x0aU))));
    if (((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
          ? (0U == (7U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))
          : (0U == (0x0000000fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))) {
        __Vdly__fpga_hf__DOT__demod__DOT__reader_data_229 
            = ((0x0000000eU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_data) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_level));
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb = ((1U 
                                                  & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                      >> 0x0000000aU) 
                                                     & (~ 
                                                        (0x0000001fU 
                                                         == 
                                                         (0x0000001fU 
                                                          & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                             >> 5U))))))
                                                  ? 0U
                                                  : 
                                                 (0x0000003fU 
                                                  & ((0x0000003fU 
                                                      == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb))
                                                      ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb)
                                                      : 
                                                     ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb)))));
    if ((1U & (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff)) 
                | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_over)) 
               | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72 = 1U;
    } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72 
            = (1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw)));
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same = ((
                                                   ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
                                                    != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev)) 
                                                   | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_over))
                                                   ? 0U
                                                   : 
                                                  (0x000007ffU 
                                                   & ((0x000007ffU 
                                                       == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same))
                                                       ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same)
                                                       : 
                                                      ((IData)(1U) 
                                                       + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same)))));
    __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = (0x000007ffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt)));
    if ((1U & (~ ((~ (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable)) 
                  | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run))))) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__x2) {
                __Vdly__fpga_hf__DOT__flite__DOT__iv2_27 = 0U;
                vlSelfRef.fpga_hf__DOT__flite__DOT__lp2 
                    = vlSelfRef.fpga_hf__DOT__flite__DOT__pk2;
            } else {
                __Vdly__fpga_hf__DOT__flite__DOT__iv2_27 
                    = (0x0000000fU & ((0x0000000fU 
                                       == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2))
                                       ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2)
                                       : ((IData)(1U) 
                                          + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2))));
            }
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__x4) {
                __Vdly__fpga_hf__DOT__flite__DOT__iv4_28 = 0U;
                vlSelfRef.fpga_hf__DOT__flite__DOT__lp4 
                    = vlSelfRef.fpga_hf__DOT__flite__DOT__pk4;
            } else {
                __Vdly__fpga_hf__DOT__flite__DOT__iv4_28 
                    = (0x0000000fU & ((0x0000000fU 
                                       == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4))
                                       ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4)
                                       : ((IData)(1U) 
                                          + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4))));
            }
            __Vdly__fpga_hf__DOT__flite__DOT__pk2_29 
                = (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__x2) 
                    | ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a2) 
                       > (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2)))
                    ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a2)
                    : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2));
            __Vdly__fpga_hf__DOT__flite__DOT__pk4_30 
                = (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__x4) 
                    | ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a4) 
                       > (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4)))
                    ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a4)
                    : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4));
            vlSelfRef.fpga_hf__DOT__flite__DOT__s2 
                = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2) 
                         >> 0x0dU));
        }
    }
    if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))) {
        __Vdly__fpga_hf__DOT__flite__DOT__wp_22 = (0x000000ffU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__wp)));
        vlSelfRef.fpga_hf__DOT__flite__DOT__now = vlSelfRef.fpga_hf__DOT__flite__DOT__tot;
        vlSelfRef.fpga_hf__DOT__flite__DOT__d2 = (0x00003fffU 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__add) 
                                                     >> 2U));
    }
    if ((1U & (~ ((~ (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable)) 
                  | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run))))) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
            vlSelfRef.fpga_hf__DOT__flite__DOT__s4 
                = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4) 
                         >> 0x0dU));
        }
    }
    if ((1U & ((~ (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable)) 
               | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run)))) {
        __Vdly__fpga_hf__DOT__flite__DOT__ok2_23 = 0U;
        __Vdly__fpga_hf__DOT__flite__DOT__ok4_24 = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__x2) {
            __Vdly__fpga_hf__DOT__flite__DOT__ok2_23 
                = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fit2)
                    ? (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__ok2)))
                    : 0U);
        } else if ((8U < (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2))) {
            __Vdly__fpga_hf__DOT__flite__DOT__ok2_23 = 0U;
        }
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__x4) {
            __Vdly__fpga_hf__DOT__flite__DOT__ok4_24 
                = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fit4)
                    ? (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__ok4)))
                    : 0U);
        } else if ((4U < (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4))) {
            __Vdly__fpga_hf__DOT__flite__DOT__ok4_24 = 0U;
        }
    }
    if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) {
        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
             & (0x0140U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 = 1U;
            __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102 = 0U;
            __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 1U;
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
                    & (0x0060U <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 = 1U;
            if ((((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15)) 
                   | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20) 
                      & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x))) 
                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active)) 
                 & (~ (7U == (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits) 
                                    >> 1U)))))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102 
                    = (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits) 
                                      + ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_two)
                                          ? 2U : 1U)));
            }
            if ((1U & (~ (((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10) 
                             | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15)) 
                            | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20) 
                               & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x))) 
                           & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active)) 
                          & (~ (7U == (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits) 
                                             >> 1U)))))))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 0U;
            }
        } else if ((0x0140U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 
                = (0x000001ffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
            if ((0x013fU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 0U;
            }
        }
        if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state))) {
            if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state))) {
                if ((0x40U == (0x0000007fU & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt)))) {
                    __Vdly__fpga_hf__DOT__sniff__DOT__b_sh_106 
                        = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
                            << 9U) | (0x000001ffU & 
                                      ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh) 
                                       >> 1U)));
                }
                if ((0x04c1U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt))) {
                    __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 0U;
                }
            } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall) {
                __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 3U;
            } else if ((0x0200U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 0U;
            }
            if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state)))) {
                if (vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall) {
                    __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = 0U;
                }
            }
        } else if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state))) {
            if (vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) {
                __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = 0U;
                __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 
                    = ((0x04a0U <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt))
                        ? 2U : 0U);
            } else if ((0x0600U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 0U;
            }
        } else {
            __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105 = 0U;
            if (vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall) {
                __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 1U;
            }
        }
    } else {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 0U;
    }
    if ((0x3cU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100 = 0U;
    }
    if (((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_lock)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127 = 1U;
        __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126 = 0x0fU;
        __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128 = 0U;
        __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125 
            = (0x0000ffffU & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl);
    } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_norm) {
        if ((IData)((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh) 
                      >> 0x0000000fU) | (0U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127 = 0U;
            __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128 = 5U;
        }
        if ((1U & (~ (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh) 
                       >> 0x0fU) | (0U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp)))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126 
                = (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp) 
                                  - (IData)(1U)));
            __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125 
                = (0x0000fffeU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh) 
                                  << 1U));
        }
    } else if (((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
                & (0U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128 
            = (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n) 
                     - (IData)(1U)));
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
         ^ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112 = 0U;
    } else if ((1U & (~ (7U == (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet) 
                                      >> 8U)))))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112 
            = (0x000007ffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet)));
    }
    if ((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
          & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_long)) 
         & (0x01e0U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114 = 1U;
    } else if ((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
                 & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev))) 
                & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_was_long))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114 
            = (1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done) 
                        & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait) 
                           >> 0x0cU))));
    }
    __Vdly__fpga_hf__DOT__sniff__DOT__f_wait_92 = (0x0000003fU 
                                                   & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_new)
                                                       ? 
                                                      ((3U 
                                                        == 
                                                        (3U 
                                                         & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                                            >> 2U)))
                                                        ? 0x0bU
                                                        : 
                                                       ((2U 
                                                         == 
                                                         (3U 
                                                          & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                                             >> 2U)))
                                                         ? 0x16U
                                                         : 0x2cU))
                                                       : 
                                                      ((0U 
                                                        != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait))
                                                        ? 
                                                       ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait) 
                                                        - (IData)(1U))
                                                        : 0U)));
    if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
        __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_mag_190 
            = ((0x0000000eU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_mag) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag));
        __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_dip_191 
            = ((0x0000000eU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip) 
                               << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_dip));
        __Vdly__fpga_hf__DOT__demod__DOT__iq_tq_192 
            = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag) 
                | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_dip))
                ? 0U : (0x0000001fU & ((0x00000010U 
                                        & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq))
                                        ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq)
                                        : ((IData)(1U) 
                                           + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq)))));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iqbit = 
            (1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tclip)
                    ? (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip) 
                        >> 3U) | (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_fill) 
                                   & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iqbit)) 
                                  & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip) 
                                     >> 2U))) : (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_mag) 
                                                  >> 3U) 
                                                 | (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_fill) 
                                                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iqbit)) 
                                                    & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_mag) 
                                                       >> 2U)))));
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active) 
         | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
            & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff))))) {
        __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 = 0U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tclip = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end) {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep) {
            if ((0x18U > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap))) {
                if ((1U & (~ ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_n)) 
                              & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans5)))))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_n)));
                }
                if (((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_n)) 
                     & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans5)))) {
                    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tclip = 1U;
                }
            } else {
                __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 = 1U;
            }
        } else {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176 = 0U;
        }
    }
    if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_deep_1) {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197 = 0U;
            __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196 = 0U;
            __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195 = 0U;
        } else {
            if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw) 
                          >> 4U)))) {
                __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197 
                    = (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw)));
            }
            if (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw) 
                     >> 4U)) & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
                                > vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet))) {
                __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1;
            }
            if ((vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
                 > vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak)) {
                __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1;
            } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag) {
                __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195 
                    = (0x0001ffffU & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak 
                                      - (1U | (0x000000feU 
                                               & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak 
                                                  >> 9U)))));
            }
        }
        if ((1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_deep_1) 
                   | (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq) 
                       >> 4U) & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag) 
                                    | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_dip))))))) {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194 = 0U;
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_dip))) {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194 
                = ((IData)((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq) 
                             >> 4U) | (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
                                       > (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak 
                                          << 2U))))
                    ? 1U : ((4U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans) 
                                   | (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans) 
                                       << 1U) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans) 
                                                 << 2U)))) 
                            | ((2U & ((0xfffffffeU 
                                       & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans)) 
                                      ^ ((IData)((1U 
                                                  == 
                                                  (5U 
                                                   & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans)))) 
                                         << 1U))) | (IData)(
                                                            (1U 
                                                             != 
                                                             (5U 
                                                              & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans)))))));
        }
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_blk_i 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_blk_q 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_blk 
            = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_cur) 
               | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_cur));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk_1 
            = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk) 
               | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_back));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_blk 
            = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_cur) 
                     | (~ (0U != (3U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                        >> 8U))))));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_deep_1 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_cur 
            = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_nxt) 
               | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_nxt));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk 
            = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_cur) 
                | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src)) 
               | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_cur = 0U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_nxt = 0U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_cur = 0U;
    } else {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_blk) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_blk = 1U;
        }
        if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src) 
             | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp))) {
            if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_back) {
                vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk_1 = 1U;
                vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk = 1U;
            }
            vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_cur = 1U;
        }
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_cur) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_cur = 1U;
        }
        if ((1U & (~ (0U != (3U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                   >> 8U)))))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_cur = 1U;
        }
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_nxt) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_nxt = 1U;
        }
    }
    if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
        __Vtemp_1 = VL_MATCHMASKED_I(14, (0x00003fffU 
                                          & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp 
                                             >> 3U)), Vfpga_hf__ConstPool__CONST_0);
        __Vdly__fpga_hf__DOT__sniff__DOT__q_amp_131 
            = ((0x0000fff0U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_amp) 
                               << 4U)) | Vfpga_hf__ConstPool__TABLE_0
               [__Vtemp_1]);
    }
    if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
        if (((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph)) 
             & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age) 
                   >> 0x0eU)))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age 
                = (0x00007fffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age)));
        }
    } else {
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age = 0U;
    }
    __Vdly__fpga_hf__DOT__demod__DOT__iq_dip_deep_171 
        = ((~ (0U != (7U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                            >> 7U)))) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep) 
                                         | (0x0068U 
                                            > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tw = ((0U 
                                                  != 
                                                  (7U 
                                                   & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                                      >> 7U)))
                                                  ? 0U
                                                  : 
                                                 ((0x0fU 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tw))
                                                   ? 0x0000000fU
                                                   : 
                                                  (0x0000000fU 
                                                   & ((IData)(1U) 
                                                      + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tw)))));
    if ((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        __Vdly__fpga_hf__DOT__c_bits_13 = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__push)
                                            ? (2U | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__push_bit))
                                            : 1U);
        vlSelfRef.fpga_hf__DOT__c_start = vlSelfRef.fpga_hf__DOT__flite__DOT__sync;
    } else {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__push) {
            __Vdly__fpga_hf__DOT__c_bits_13 = ((0x0000003eU 
                                                & ((IData)(vlSelfRef.fpga_hf__DOT__c_bits) 
                                                   << 1U)) 
                                               | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__push_bit));
        }
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__sync) {
            vlSelfRef.fpga_hf__DOT__c_start = 1U;
        }
    }
    __Vdly__fpga_hf__DOT__demod__DOT__rd_rr_149 = (
                                                   (0x000000ffU 
                                                    == 
                                                    (0x000000ffU 
                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                                        >> 2U)))
                                                    ? 
                                                   ((0x1fU 
                                                     == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))
                                                     ? 0x0000001fU
                                                     : 
                                                    (0x0000001fU 
                                                     & ((IData)(1U) 
                                                        + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))))
                                                    : 0U);
    if ((1U & (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on)) 
                | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rdr)) 
               | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
                  & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff)))))) {
        __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost = 0U;
    } else {
        if (((((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
               & (2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) 
              & (0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) 
             & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_lo) 
                >> 0x0fU))) {
            if ((0x0cU > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
                __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
            } else {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 3U;
            }
        }
        if (((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
             & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
            if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))) {
                if (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_pres)) 
                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
                }
            }
        }
        if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
            if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
                    if (((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)) 
                         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_weak))) {
                        __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
                        __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
                    } else if ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
                        if (((vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                              >> 0x10U) & (0x0cU > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)))) {
                            __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
                            __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
                        } else if ((0x00010000U & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p)) {
                            __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 3U;
                        }
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 
                    = (3U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n)));
                if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 2U;
                }
            } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present) {
                if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 
                        = (3U & 0U);
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 1U;
                } else {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 
                        = (3U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n)));
                }
            } else {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 
                    = (3U & 0U);
            }
            if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                  >> 1U) & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_strong))) {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205 
                    = (3U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_j)));
                if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_j))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 3U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
                }
            } else {
                __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205 = 0U;
            }
            if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                  >> 1U) & ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
                            | (2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))))) {
                if (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present)) 
                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203 = 0U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202 = 0U;
                }
            }
        }
        if (((((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
               & (2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) 
              & (0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) 
             & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_lo) 
                >> 0x0fU))) {
            if ((0x0cU <= (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) {
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost = 0U;
            }
        }
        if (((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
             & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
            if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))) {
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost 
                    = (1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_pres)));
            }
        }
        if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
            if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                  >> 1U) & ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
                            | (2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))))) {
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lost 
                    = (1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present)));
            }
        }
    }
    if ((1U & (~ (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on)) 
                   | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rdr)) 
                  | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
                     & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff))))))) {
        if (((((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
               & (2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) 
              & (0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) 
             & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_lo) 
                >> 0x0fU))) {
            if ((0x0cU <= (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) {
                __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208 = 4U;
                __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 0U;
                __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = 0U;
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go = 0U;
            }
        }
        if (((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
             & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
            __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208 
                = ((0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))
                    ? (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc) 
                                      - (IData)(1U)))
                    : 0x0000000fU);
            if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))) {
                if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                     & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt)))) {
                    if ((9U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c))) {
                        __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 1U;
                    }
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 
                        = (0x0000000fU & ((IData)(1U) 
                                          + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c)));
                }
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go = 1U;
            }
            if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt) {
                if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi) 
                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_lo) 
                        >> 0x0fU))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208 = 4U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 0U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = 0U;
                }
            }
        }
        if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
            if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
                    if ((0x0fU != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w))) {
                        __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219 
                            = (0x0000000fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)));
                    }
                    if ((1U & (~ ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)) 
                                  & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_weak))))) {
                        if ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
                            if (VL_GTS_III(15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next), (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_A))) {
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hp_A 
                                    = vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next;
                            }
                        }
                    }
                }
                if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                    if ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
                        if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt)))) {
                            if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false)))) {
                                if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                     == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))) {
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215 
                                        = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_di)
                                            ? (3U & 
                                               ((IData)(1U) 
                                                + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ci)))
                                            : 0U);
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216 
                                        = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_dq)
                                            ? (3U & 
                                               ((IData)(1U) 
                                                + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_cq)))
                                            : 0U);
                                    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_di) 
                                         & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ci)))) {
                                        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si 
                                            = (1U & 
                                               (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si)));
                                    }
                                    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_dq) 
                                         & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_cq)))) {
                                        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq 
                                            = (1U & 
                                               (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq)));
                                    }
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go = 1U;
                                }
                            }
                        }
                        if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt) {
                            if ((0x00010000U & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p)) {
                                if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi) 
                                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present))) {
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 = 1U;
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 0U;
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = 0U;
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp 
                                        = ((0x00020000U 
                                            & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                                               << 1U)) 
                                           | vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p);
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai 
                                        = ((0x00018000U 
                                            & ((- (IData)(
                                                          (1U 
                                                           & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i) 
                                                              >> 0x0eU)))) 
                                               << 0x0000000fU)) 
                                           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i));
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq 
                                        = ((0x00018000U 
                                            & ((- (IData)(
                                                          (1U 
                                                           & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q) 
                                                              >> 0x0eU)))) 
                                               << 0x0000000fU)) 
                                           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q));
                                }
                            }
                        } else {
                            if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false)))) {
                                if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                     == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))) {
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 = 0U;
                                    if (vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) {
                                        __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 
                                            = (0x0000000fU 
                                               & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c)));
                                    }
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp = 0U;
                                } else {
                                    __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 
                                        = (7U & ((IData)(1U) 
                                                 + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn)));
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp 
                                        = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum;
                                }
                                if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                     != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))) {
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai 
                                        = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bi;
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq 
                                        = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bq;
                                }
                            }
                            if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false) {
                                __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 1U;
                            } else if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                        == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))) {
                                if (vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) {
                                    if ((9U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c))) {
                                        __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 1U;
                                    }
                                }
                            }
                        }
                    }
                } else if ((1U & (~ ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)) 
                                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_weak))))) {
                    if ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
                        if ((1U & (~ ((vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                                       >> 0x10U) & 
                                      (0x0cU > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w)))))) {
                            if ((0x00010000U & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p)) {
                                __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212 = 1U;
                                __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206 = 0U;
                                __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207 = 0U;
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go = 0U;
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp 
                                    = ((0x00020000U 
                                        & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                                           << 1U)) 
                                       | vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p);
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai 
                                    = ((0x00018000U 
                                        & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i) 
                                                          >> 0x0eU)))) 
                                           << 0x0000000fU)) 
                                       | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i));
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq 
                                    = ((0x00018000U 
                                        & ((- (IData)(
                                                      (1U 
                                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q) 
                                                          >> 0x0eU)))) 
                                           << 0x0000000fU)) 
                                       | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q));
                            }
                        }
                    }
                }
            } else if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n))) {
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219 = 0U;
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_A = 0U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215 = 0U;
                    __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216 = 0U;
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si 
                        = (1U & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri 
                                 >> 0x10U));
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq 
                        = (1U & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq 
                                 >> 0x10U));
                }
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri;
                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq;
            } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present) {
                if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n))) {
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai = 0U;
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq = 0U;
                }
            }
        }
        if (((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
             & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)))) {
            if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))) {
                if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                     & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt)))) {
                    if ((9U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c))) {
                        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi 
                            = (1U & (~ (IData)(vlSelfRef.__Vdfg_Regularize_203)));
                    }
                }
            }
            if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt) {
                if (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next) 
                         >> 0x0eU)) & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_pres))) {
                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi = 1U;
                }
            }
        }
        if ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
            if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                          >> 1U)))) {
                if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                    if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n))) {
                        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl 
                            = (0x00007fffU & ((((0x0001ffffU 
                                                 & (- (IData)(
                                                              (1U 
                                                               & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq 
                                                                  >> 0x00000010U))))) 
                                                ^ vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq) 
                                               + ((0x0001ffffU 
                                                   & (- (IData)(
                                                                (1U 
                                                                 & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri 
                                                                    >> 0x00000010U))))) 
                                                  ^ vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri)) 
                                              >> 3U));
                    }
                }
            }
            if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))) {
                    if ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
                        if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt) {
                            if ((1U & (~ (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                                          >> 0x10U)))) {
                                vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi = 1U;
                            }
                        } else if (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false) {
                            vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi = 1U;
                        } else if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                    == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))) {
                            if (vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) {
                                if ((9U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c))) {
                                    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi 
                                        = (1U & (~ (IData)(vlSelfRef.__Vdfg_Regularize_203)));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) {
        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_new) 
             | ((~ (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle) 
                     >> 0x0000000dU) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy))) 
                & (0x07ffU == (0x000007ffU & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle)))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95 
                = (0x000007ffU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak) 
                                  - (0x000000ffU & 
                                     ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak) 
                                      >> 3U))));
        } else if ((((0U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait)) 
                     & (~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step) 
                           >> 0x0bU))) & ((0x000007ffU 
                                           & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step)) 
                                          > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95 
                = (0x000007ffU & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step));
        }
    } else {
        __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95 = 0U;
    }
    if ((1U & ((((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)) 
                 | (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b))) 
                | (0U == (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                >> 2U)))) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118 = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run) {
        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt) 
             == (0x40U >> (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                 >> 2U))))) {
            if ((9U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_bit))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118 = 0U;
            }
        }
    } else {
        __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall;
    }
    if (((((((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick)) 
             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cwin)) 
            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cnear)) 
           & (~ ((0U == (0x0000003fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                        >> 5U))) | 
                 (0x3fU == (0x0000003fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                           >> 5U)))))) 
          & ((0U != (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cx) 
                                    >> 6U))) & (0x0fU 
                                                != 
                                                (0x0000000fU 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cx) 
                                                    >> 6U))))) 
         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq) 
            >> 4U))) {
        __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x;
    } else if ((((((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                   & (0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick))) 
                  & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qwin)) 
                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_near)) 
                & (0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)))) {
        __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157 
            = (0x000003ffU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base) 
                              + (1U | (0x000003feU 
                                       & ((- (IData)(
                                                     (1U 
                                                      & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                         >> 0x0aU)))) 
                                          << 1U)))));
    }
    if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah) {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151 = 0U;
            __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150 = 0U;
        }
        if ((0x00ffU != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153 
                = (0x000001ffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet)));
        }
        if ((0x00ffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm = 0U;
        }
    } else {
        if ((0x3fU != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151 
                = (0x0000003fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w)));
        }
        __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153 = 0U;
        if (((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
               >> 0x0000000aU) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w) 
                                  >= (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_wmin))) 
             | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w) 
                == (0x0000003fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_wmin) 
                                   | (- (IData)((0U 
                                                 == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))))))))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150 = 1U;
        }
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm = 1U;
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff)))) {
        __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150 = 1U;
        __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174 = 0xffU;
    } else {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = 1U;
        } else if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one) 
                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
                    & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = 0U;
        } else if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one) 
                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
                    & (0x00ffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet)))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161 = 0U;
        }
        if (((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end) 
               & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep)) 
              & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_last_deep)) 
             & (((0U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)) 
                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active))
                 ? ((3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)) 
                    & (0x14U > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap)))
                 : (0x18U > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap))))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174 = 0U;
        } else if ((0xffU != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174 
                = (0x000000ffU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold)));
        }
    }
    if (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end) {
        __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180 
            = (7U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tgt) 
                     + (0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))));
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_last_deep 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep;
    } else {
        if ((0x1fU != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap))) {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172 
                = (0x0000001fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap)));
        }
        if (((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph)) 
             & (4U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl)))) {
            __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180 
                = (7U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl)));
        }
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff)))) {
        __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 = 0U;
        __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157 = 0x01c0U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm = 0U;
    } else {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 = 0U;
            __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 = 0U;
        } else if ((1U & (~ (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one) 
                              & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
                             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start))))) {
            if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one) 
                  & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
                 & (0x00ffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet)))) {
                __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak_o;
                __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 
                    = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip_o;
            }
        }
        if ((((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
              & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                    >> 0x0aU))) & ((0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)) 
                                   > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak)))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159 
                = (0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc));
        }
        if ((((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah)) 
              & (0x03fcU == (0x03fcU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x)))) 
             & (0x1fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr)))) {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160 = 1U;
        }
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swq = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swing;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute_q = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_prev = vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level;
    if ((2U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))) {
        vlSelfRef.fpga_hf__DOT__flite__DOT__part = vlSelfRef.fpga_hf__DOT__flite__DOT__neg;
    }
    if ((3U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))) {
        vlSelfRef.fpga_hf__DOT__flite__DOT__part = vlSelfRef.fpga_hf__DOT__flite__DOT__neg;
        vlSelfRef.fpga_hf__DOT__flite__DOT__d4 = (0x00003fffU 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__add) 
                                                     >> 2U));
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_dq = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d;
    vlSelfRef.fpga_hf__DOT__flite__DOT__rq = vlSelfRef.fpga_hf__DOT__flite__DOT__ml
        [(0x000000ffU & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__wp) 
                         - ((1U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))
                             ? 4U : ((2U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div))
                                      ? 8U : 0x10U))))];
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_start 
        = vlSelfRef.fpga_hf__DOT__sniff__DOT__f_new;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_min = (0x000007ffU 
                                                 & ((0x000003ffU 
                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak) 
                                                        >> 1U)) 
                                                    + 
                                                    ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)
                                                      ? 0U
                                                      : 
                                                     (0x000001ffU 
                                                      & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak) 
                                                         >> 2U)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dp = (1U 
                                                 & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                     >> 0x0000000aU) 
                                                    & (~ 
                                                       (0x0000001fU 
                                                        == 
                                                        (0x0000001fU 
                                                         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                            >> 5U))))));
    if ((0x20U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp0 
            = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
               | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute));
    }
    if ((0U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp1 
            = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
               | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute));
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rep = 0U;
    if ((((0U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)) 
          & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_q)) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah)))) {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active) {
            if ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))) {
                __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227 
                    = ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8))
                        ? 0U : (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                                     >> 2U)) & (3U 
                                                == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))
                                 ? 0U : ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                                           >> 2U) & 
                                          (5U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))
                                          ? 0U : (7U 
                                                  & ((4U 
                                                      & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8))
                                                      ? 
                                                     (VL_LTS_III(3, 0U, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side))
                                                       ? 7U
                                                       : 
                                                      ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side) 
                                                       - (IData)(1U)))
                                                      : 
                                                     (VL_GTS_III(3, 0U, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side))
                                                       ? 1U
                                                       : 
                                                      ((IData)(1U) 
                                                       + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side))))))));
                if ((0U != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8))) {
                    if (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                             >> 2U)) & (3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))) {
                        __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 
                            = (0x0000001fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly) 
                                              - (IData)(1U)));
                    } else if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                                 >> 2U) & (5U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))) {
                        __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 
                            = (0x0000001fU & ((IData)(1U) 
                                              + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly)));
                    }
                    if ((1U & (~ ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                                      >> 2U)) & (3U 
                                                 == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))))) {
                        if ((((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8) 
                              >> 2U) & (5U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side)))) {
                            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rep = 1U;
                        }
                    }
                }
            } else if ((VL_LTES_III(7, 1U, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly_t)) 
                        & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d) 
                               & ((~ (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist 
                                      >> (0x0000001fU 
                                          & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly_t)))) 
                                  & VL_GTS_III(6, 0U, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e))))) 
                           & VL_GTES_III(7, 0x1fU, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly_t))))) {
                __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 
                    = (0x0000001fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly_t));
            }
        } else {
            __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227 = 0U;
            __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228 
                = ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
                    ? (8U | (7U & ((IData)(3U) - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))
                    : (0x00000010U | (0x0000000fU & 
                                      ((IData)(6U) 
                                       - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))));
        }
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
         | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__b_eof = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__b_eof = 
            (1U & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet) 
                       >> 0x0aU)) & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done))));
    }
    if ((1U & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff)) 
               | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a) 
                  | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b))))) {
        vlSelfRef.fpga_hf__DOT__type_c = 0U;
    } else if (vlSelfRef.fpga_hf__DOT__flite__DOT__sync) {
        vlSelfRef.fpga_hf__DOT__type_c = 1U;
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_xp = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_low_q = 
        (1U & (~ (0U != (7U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                               >> 7U)))));
    if ((1U & ((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
               | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr)
                   ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)
                   : (3U == (3U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))))) {
        vlSelfRef.ssp_clk = 1U;
    } else if ((1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr)
                       ? (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))
                       : (1U == (3U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))))) {
        vlSelfRef.ssp_clk = 0U;
    }
    if (((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
         | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr) 
            & (0x23U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))))) {
        vlSelfRef.ssp_frame = 0U;
    } else if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr)
                 ? (1U == (0x0000001fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))
                 : (0x3fU == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))) {
        vlSelfRef.ssp_frame = 1U;
    }
    if ((3U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))) {
        __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130 
            = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_push)
                ? (2U | (1U & (~ (IData)(vlSelfRef.__Vdfg_Regularize_203))))
                : 1U);
        __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134 
            = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
                | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a))
                ? (0x00000208U | ((0x0000fc00U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__word_106)) 
                                  | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a) 
                                      << 1U) | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a)
                                                 ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__pinned)
                                                 : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b)))))
                : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__word_106));
        __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129 
            = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_push)
                ? (2U | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_val))
                : 1U);
        vlSelfRef.fpga_hf__DOT__sniff__DOT__pinned 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__pin_all;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__second 
            = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a)
                ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_amp)
                : ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b)
                    ? (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd) 
                        << 0x0000000aU) | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__card_b))
                    : ((((3U == (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                       >> 2U))) ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_lv)
                          : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_data)) 
                        << 8U) | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sym) 
                                   << 6U) | ((0U != 
                                              (3U & (IData)(vlSelfRef.fpga_hf__DOT__rate)))
                                              ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag)
                                              : ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)
                                                  ? 0U
                                                  : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_data)))))));
        vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
                                                   | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a));
    } else {
        __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130 
            = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_push)
                ? ((0x0000003eU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag) 
                                   << 1U)) | (1U & 
                                              (~ (IData)(vlSelfRef.__Vdfg_Regularize_203))))
                : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag));
        if ((1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr)
                    ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)
                    : (3U == (3U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134 
                = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr) 
                    & (0x23U == (0x0000003fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))
                    ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__second)
                    : (0x0000fffeU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__to_arm) 
                                      << 1U)));
        }
        __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129 
            = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_push)
                ? ((0x0000003eU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd) 
                                   << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_val))
                : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd));
    }
    if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_i 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_q 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x;
    } else {
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_i 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i;
        vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_q 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q;
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fade = __Vdly__fpga_hf__DOT__sniff__DOT__a_fade_67;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak = __Vdly__fpga_hf__DOT__sniff__DOT__a_peak_68;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle = __Vdly__fpga_hf__DOT__sniff__DOT__b_idle_69;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_peak = __Vdly__fpga_hf__DOT__sniff__DOT__b_peak_70;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs = __Vdly__fpga_hf__DOT__demod__DOT__rd_qs_147;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_rail = __Vdly__fpga_hf__DOT__sniff__DOT__a_rail_74;
    vlSelfRef.fpga_hf__DOT__flite__DOT__ok2 = __Vdly__fpga_hf__DOT__flite__DOT__ok2_23;
    vlSelfRef.fpga_hf__DOT__flite__DOT__iv2 = __Vdly__fpga_hf__DOT__flite__DOT__iv2_27;
    vlSelfRef.fpga_hf__DOT__flite__DOT__ok4 = __Vdly__fpga_hf__DOT__flite__DOT__ok4_24;
    vlSelfRef.fpga_hf__DOT__flite__DOT__iv4 = __Vdly__fpga_hf__DOT__flite__DOT__iv4_28;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low = __Vdly__fpga_hf__DOT__sniff__DOT__a_low_73;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last = __Vdly__fpga_hf__DOT__sniff__DOT__a_last_81;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since = __Vdly__fpga_hf__DOT__sniff__DOT__a_since_82;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n = __Vdly__fpga_hf__DOT__sniff__DOT__lv_n_128;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist = __Vdly__fpga_hf__DOT__demod__DOT__rd_hist_222;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly = __Vdly__fpga_hf__DOT__demod__DOT__rd_dly_228;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun = __Vdly__fpga_hf__DOT__sniff__DOT__b_arun_79;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last = __Vdly__fpga_hf__DOT__sniff__DOT__b_last_83;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since = __Vdly__fpga_hf__DOT__sniff__DOT__b_since_84;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait = __Vdly__fpga_hf__DOT__sniff__DOT__b_wait_115;
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__run) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
                if (vlSelfRef.fpga_hf__DOT__flite__DOT__samp) {
                    __Vdly__fpga_hf__DOT__flite__DOT__loud_51 
                        = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__big)
                            ? (3U & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__loud)))
                            : 0U);
                    if (((~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__got)) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_n) 
                            | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i)))) {
                        __Vdly__fpga_hf__DOT__flite__DOT__got_46 = 1U;
                    }
                    __Vdly__fpga_hf__DOT__flite__DOT__half_41 
                        = (1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)));
                    if (vlSelfRef.fpga_hf__DOT__flite__DOT__half) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__run1 
                            = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole)
                                ? (0x0000001fU & ((0x0000001fU 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run1))
                                                   ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run1)
                                                   : 
                                                  ((IData)(1U) 
                                                   + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run1))))
                                : 0U);
                    }
                    if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)))) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__run0 
                            = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole)
                                ? (0x0000001fU & ((0x0000001fU 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run0))
                                                   ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run0)
                                                   : 
                                                  ((IData)(1U) 
                                                   + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run0))))
                                : 0U);
                    }
                    if ((((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__dim) 
                          & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__faint)) 
                         | ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__big) 
                            & (3U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__loud))))) {
                        __Vdly__fpga_hf__DOT__flite__DOT__run_52 = 0U;
                    }
                }
            }
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock2) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4))) {
            __Vdly__fpga_hf__DOT__flite__DOT__loud_51 = 0U;
            __Vdly__fpga_hf__DOT__flite__DOT__got_46 = 0U;
            __Vdly__fpga_hf__DOT__flite__DOT__half_41 = 0U;
            vlSelfRef.fpga_hf__DOT__flite__DOT__run1 = 0U;
            vlSelfRef.fpga_hf__DOT__flite__DOT__run0 = 0U;
            __Vdly__fpga_hf__DOT__flite__DOT__run_52 = 1U;
        }
    } else {
        __Vdly__fpga_hf__DOT__flite__DOT__run_52 = 0U;
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__loud = __Vdly__fpga_hf__DOT__flite__DOT__loud_51;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_w = __Vdly__fpga_hf__DOT__demod__DOT__rd_w_151;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold = __Vdly__fpga_hf__DOT__demod__DOT__rd_hold_174;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl = __Vdly__fpga_hf__DOT__demod__DOT__iq_dl_180;
    if ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
        __Vdly_Val__fpga_hf__DOT__demod__DOT__hp_ring_237 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__hp_Tn;
        __Vdly_Dim0__fpga_hf__DOT__demod__DOT__hp_ring_238 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph;
        __Vdly_Set__fpga_hf__DOT__demod__DOT__hp_ring_239 = 1U;
    }
    if (__Vdly_Set__fpga_hf__DOT__demod__DOT__hp_ring_239) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__hp_ring[__Vdly_Dim0__fpga_hf__DOT__demod__DOT__hp_ring_238] 
            = __Vdly_Val__fpga_hf__DOT__demod__DOT__hp_ring_237;
    }
    vlSelfRef.fpga_hf__DOT__c_bits = __Vdly__fpga_hf__DOT__c_bits_13;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_mag = __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_mag_190;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip = __Vdly__fpga_hf__DOT__demod__DOT__iq_sr_dip_191;
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__run) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
                __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 
                    = (7U & ((0U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr))
                              ? (3U | (- (IData)((1U 
                                                  & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fast))))))
                              : ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr) 
                                 - (IData)(1U))));
                if ((((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__late) 
                      & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__s_was) 
                         == (1U & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d) 
                                   >> 0x0dU)))) & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__peak))) {
                    if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a) 
                         > (0x00003fffU & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a_early) 
                                           + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__slack))))) {
                        if ((5U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__vote))) {
                            __Vdly__fpga_hf__DOT__flite__DOT__vote_53 = 0U;
                            __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 
                                = vlSelfRef.fpga_hf__DOT__flite__DOT__tmr;
                        } else {
                            __Vdly__fpga_hf__DOT__flite__DOT__vote_53 
                                = (0x0000000fU & ((IData)(1U) 
                                                  + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__vote)));
                        }
                    } else if (((0x00003fffU & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a) 
                                                + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__slack))) 
                                < (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a_early))) {
                        if ((0x0bU == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__vote))) {
                            __Vdly__fpga_hf__DOT__flite__DOT__vote_53 = 0U;
                            __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 
                                = (7U & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr) 
                                         - (IData)(2U)));
                        } else {
                            __Vdly__fpga_hf__DOT__flite__DOT__vote_53 
                                = (0x0000000fU & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__vote) 
                                                  - (IData)(1U)));
                        }
                    }
                }
            }
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock2) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4))) {
            __Vdly__fpga_hf__DOT__flite__DOT__vote_53 = 0U;
            __Vdly__fpga_hf__DOT__flite__DOT__tmr_36 
                = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4)
                    ? 1U : 3U);
        }
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__vote = __Vdly__fpga_hf__DOT__flite__DOT__vote_53;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_norm = __Vdly__fpga_hf__DOT__sniff__DOT__lv_norm_127;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh = __Vdly__fpga_hf__DOT__sniff__DOT__lv_sh_125;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp = __Vdly__fpga_hf__DOT__sniff__DOT__lv_exp_126;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ci = __Vdly__fpga_hf__DOT__demod__DOT__hb_ci_215;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_cq = __Vdly__fpga_hf__DOT__demod__DOT__hb_cq_216;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one = __Vdly__fpga_hf__DOT__demod__DOT__rd_one_161;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr = __Vdly__fpga_hf__DOT__demod__DOT__rd_rr_149;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle = __Vdly__fpga_hf__DOT__sniff__DOT__f_idle_94;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait = __Vdly__fpga_hf__DOT__sniff__DOT__f_wait_92;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_j = __Vdly__fpga_hf__DOT__demod__DOT__hb_j_205;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw = __Vdly__fpga_hf__DOT__demod__DOT__iq_qw_197;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet = __Vdly__fpga_hf__DOT__demod__DOT__iq_quiet_196;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans = __Vdly__fpga_hf__DOT__demod__DOT__iq_ans_194;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak = __Vdly__fpga_hf__DOT__demod__DOT__iq_peak_195;
    if ((1U & (~ ((((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)) 
                    | (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b))) 
                   | (0U == (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                   >> 2U)))) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy))))) {
        if (vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run) {
            __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119 
                = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt) 
                    == (0x7fU >> (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                        >> 2U)))) ? 0U
                    : (0x0000007fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt))));
            if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt) 
                 == (0x40U >> (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                     >> 2U))))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121 
                    = (0x0000000fU & ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_bit)));
            }
        } else {
            __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119 = 1U;
            __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121 = 0U;
        }
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_bit = __Vdly__fpga_hf__DOT__sniff__DOT__u_bit_121;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq = __Vdly__fpga_hf__DOT__demod__DOT__iq_tq_192;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base = __Vdly__fpga_hf__DOT__demod__DOT__rd_base_157;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__to_arm = __Vdly__fpga_hf__DOT__sniff__DOT__to_arm_134;
    if (__Vdly_Set__fpga_hf__DOT__flite__DOT__ml_233) {
        vlSelfRef.fpga_hf__DOT__flite__DOT__ml[__Vdly_Dim0__fpga_hf__DOT__flite__DOT__ml_232] 
            = __Vdly_Val__fpga_hf__DOT__flite__DOT__ml_231;
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__wp = __Vdly__fpga_hf__DOT__flite__DOT__wp_22;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak = __Vdly__fpga_hf__DOT__sniff__DOT__f_peak_95;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side = __Vdly__fpga_hf__DOT__demod__DOT__rd_side_227;
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run)))) {
            if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock2) 
                 | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4))) {
                vlSelfRef.fpga_hf__DOT__flite__DOT__lvl 
                    = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4)
                        ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4)
                        : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2));
            }
        }
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__pk2 = __Vdly__fpga_hf__DOT__flite__DOT__pk2_29;
    vlSelfRef.fpga_hf__DOT__flite__DOT__pk4 = __Vdly__fpga_hf__DOT__flite__DOT__pk4_30;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done = __Vdly__fpga_hf__DOT__sniff__DOT__b_done_114;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet = __Vdly__fpga_hf__DOT__sniff__DOT__b_quiet_112;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_old = (0x000003ffU 
                                                 & (IData)(
                                                           (vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in 
                                                            >> 0x1eU)));
    if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn)))) {
        if ((0x0bU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held))) {
            vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s 
                = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw;
        }
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d = 
        (1U & (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist 
               >> (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff = (0x00001fffU 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_then) 
                                                     - (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_now)));
    __Vdly__fpga_hf__DOT__demod__DOT__negedge_cnt_167 
        = (0x0000007fU & (((((0x0dU == (0x0000000fU 
                                        & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
                             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)) 
                            & (3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))) 
                           & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr_link)))
                           ? ((1U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_falling_edge_time))
                               ? ((IData)(2U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))
                               : ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_falling_edge_time))
                                   ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)
                                   : ((IData)(1U) + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))))
                           : ((0x7fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))
                               ? 0U : ((IData)(1U) 
                                       + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt)))));
    if (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__pre_after_hysteresis) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah)))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__reader_falling_edge_time 
            = (0x0000000fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt));
    }
    if (((((0x0dU == (0x0000000fU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt))) 
           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)) 
          & (3U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr_link)))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__reader_falling_edge_time = 8U;
    }
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s) 
         & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev)))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__b_long 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_was_long;
    }
    if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) 
                  & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff)))))) {
        if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak_o 
                = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak;
            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip_o 
                = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip;
        }
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__push = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_lock = (3U 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step = (0x00000fffU 
                                                  & ((((IData)(vlSelfRef.fpga_hf__DOT__adc_half) 
                                                       + 
                                                       (0x000003ffU 
                                                        & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in))) 
                                                      - 
                                                      (0x000003ffU 
                                                       & (IData)(
                                                                 (vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in 
                                                                  >> 0x14U)))) 
                                                     - 
                                                     (0x000003ffU 
                                                      & (IData)(
                                                                (vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in 
                                                                 >> 0x1eU)))));
    if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cwin = 1U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qwin = 1U;
        vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cx = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x;
    } else {
        if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cnear)))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cwin = 0U;
        }
        if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_near)))) {
            vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qwin = 0U;
        }
    }
    vlSelfRef.ssp_din = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__to_arm) 
                               >> 0x0000000fU));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_push = 0U;
    if ((1U & (~ ((((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)) 
                    | (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b))) 
                   | (0U == (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                   >> 2U)))) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy))))) {
        if (vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run) {
            if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt) 
                 == (0x40U >> (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                     >> 2U))))) {
                vlSelfRef.fpga_hf__DOT__sniff__DOT__u_push = 1U;
                vlSelfRef.fpga_hf__DOT__sniff__DOT__u_val 
                    = vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s;
            }
        }
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_q = vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah;
    vlSelfRef.fpga_hf__DOT__flite__DOT__fit2 = ((6U 
                                                 <= (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2)) 
                                                & ((8U 
                                                    >= (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv2)) 
                                                   & ((0x0020U 
                                                       < (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2)) 
                                                      & (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2) 
                                                          > 
                                                          (0x00000fffU 
                                                           & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lp2) 
                                                              >> 1U))) 
                                                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lp2) 
                                                            > 
                                                            (0x00000fffU 
                                                             & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk2) 
                                                                >> 1U)))))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__fit4 = ((2U 
                                                 <= (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4)) 
                                                & ((4U 
                                                    >= (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__iv4)) 
                                                   & ((0x0014U 
                                                       < (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4)) 
                                                      & (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4) 
                                                          > 
                                                          (0x00000fffU 
                                                           & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lp4) 
                                                              >> 1U))) 
                                                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lp4) 
                                                            > 
                                                            (0x00000fffU 
                                                             & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__pk4) 
                                                                >> 1U)))))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__tot = __Vdly__fpga_hf__DOT__flite__DOT__tot_15;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held = __Vdly__fpga_hf__DOT__sniff__DOT__a_held_85;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw = __Vdly__fpga_hf__DOT__sniff__DOT__a_raw_71;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ev848 = 
        ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rep) 
             | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d))) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_dq));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak = __Vdly__fpga_hf__DOT__demod__DOT__rd_peak_159;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_n = __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_n_176;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans5 = (IData)(
                                                          (5U 
                                                           == 
                                                           (5U 
                                                            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep 
        = __Vdly__fpga_hf__DOT__demod__DOT__iq_dip_deep_171;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap 
        = __Vdly__fpga_hf__DOT__demod__DOT__iq_rail_gap_172;
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__run) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
                if (vlSelfRef.fpga_hf__DOT__flite__DOT__samp) {
                    if (vlSelfRef.fpga_hf__DOT__flite__DOT__half) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__sr1 
                            = vlSelfRef.fpga_hf__DOT__flite__DOT__srn;
                    }
                    if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)))) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__sr0 
                            = vlSelfRef.fpga_hf__DOT__flite__DOT__srn;
                    }
                    vlSelfRef.fpga_hf__DOT__flite__DOT__faint 
                        = vlSelfRef.fpga_hf__DOT__flite__DOT__dim;
                    if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__got) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half) 
                            == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__sel)))) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__push = 1U;
                        vlSelfRef.fpga_hf__DOT__flite__DOT__push_bit 
                            = (1U & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d) 
                                         >> 0x0000000dU)) 
                                     ^ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__inv)));
                    }
                    vlSelfRef.fpga_hf__DOT__flite__DOT__peak 
                        = vlSelfRef.fpga_hf__DOT__flite__DOT__whole;
                    vlSelfRef.fpga_hf__DOT__flite__DOT__s_was 
                        = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d) 
                                 >> 0x0dU));
                }
                vlSelfRef.fpga_hf__DOT__flite__DOT__late 
                    = (0U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr));
            }
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock2) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4))) {
            vlSelfRef.fpga_hf__DOT__flite__DOT__sr1 = 0x00555555U;
            vlSelfRef.fpga_hf__DOT__flite__DOT__sr0 = 0x00555555U;
            vlSelfRef.fpga_hf__DOT__flite__DOT__faint = 0U;
            vlSelfRef.fpga_hf__DOT__flite__DOT__late = 0U;
        }
        if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run)))) {
            if (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock2) 
                 | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lock4))) {
                vlSelfRef.fpga_hf__DOT__flite__DOT__fast 
                    = vlSelfRef.fpga_hf__DOT__flite__DOT__lock4;
            }
        }
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__tmr = __Vdly__fpga_hf__DOT__flite__DOT__tmr_36;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_n = __Vdly__fpga_hf__DOT__demod__DOT__hb_n_203;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip = __Vdly__fpga_hf__DOT__demod__DOT__rd_clip_160;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in = __Vdly__fpga_hf__DOT__sniff__DOT__x_in_60;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_w = __Vdly__fpga_hf__DOT__demod__DOT__hb_w_219;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_quiet = __Vdly__fpga_hf__DOT__demod__DOT__rd_quiet_153;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah = __Vdly__fpga_hf__DOT__demod__DOT__rd_ah_150;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_tick = __Vdly__fpga_hf__DOT__demod__DOT__rd_tick_140;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__pin_all = __Vdly__fpga_hf__DOT__sniff__DOT__pin_all_123;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_amp = __Vdly__fpga_hf__DOT__sniff__DOT__q_amp_131;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd = __Vdly__fpga_hf__DOT__sniff__DOT__q_rd_129;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_lv = __Vdly__fpga_hf__DOT__sniff__DOT__a_lv_132;
    vlSelfRef.fpga_hf__DOT__demod__DOT__reader_data 
        = __Vdly__fpga_hf__DOT__demod__DOT__reader_data_229;
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_data = __Vdly__fpga_hf__DOT__demod__DOT__tag_data_230;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag = __Vdly__fpga_hf__DOT__sniff__DOT__q_tag_130;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run = __Vdly__fpga_hf__DOT__sniff__DOT__u_run_118;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_cnt = __Vdly__fpga_hf__DOT__sniff__DOT__u_cnt_119;
    vlSelfRef.fpga_hf__DOT__flite__DOT__add = (0x0000ffffU 
                                               & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__part) 
                                                  + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__rq)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc = __Vdly__fpga_hf__DOT__demod__DOT__hp_sc_208;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c = __Vdly__fpga_hf__DOT__demod__DOT__hb_c_207;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt = __Vdly__fpga_hf__DOT__demod__DOT__hb_hunt_206;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn = __Vdly__fpga_hf__DOT__demod__DOT__hb_gn_212;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st = __Vdly__fpga_hf__DOT__demod__DOT__hb_st_202;
    vlSelfRef.fpga_hf__DOT__flite__DOT__neg = (0x0000ffffU 
                                               & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__now) 
                                                  - 
                                                  ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__rq) 
                                                   << 1U)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level 
        = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s) 
           | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cap));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_now = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_then = vlSelfRef.fpga_hf__DOT__sniff__DOT__x_ram
        [(0x000000ffU & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp) 
                         - (IData)(0x0fU)))];
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs = (0x00000fffU 
                                                 & ((0x00001000U 
                                                     & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff))
                                                     ? 
                                                    (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff))
                                                     : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__pre_after_hysteresis 
        = vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev = vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s;
    fpga_hf__DOT__demod__DOT__iq_pk_a = ((vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
                                          > vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak)
                                          ? vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1
                                          : vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak);
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm) 
                                                 | (0x000000ffU 
                                                    == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sym = ((5U 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n))
                                                   ? 1U
                                                   : 
                                                  (3U 
                                                   & ((4U 
                                                       == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n))
                                                       ? 
                                                      ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp) 
                                                       >> 2U)
                                                       : 
                                                      ((3U 
                                                        == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n))
                                                        ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp)
                                                        : 
                                                       ((2U 
                                                         == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n))
                                                         ? 
                                                        ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh) 
                                                         >> 0x0000000dU)
                                                         : 
                                                        ((1U 
                                                          == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n))
                                                          ? 
                                                         ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh) 
                                                          >> 0x0000000bU)
                                                          : 
                                                         ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__pinned) 
                                                          << 1U)))))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__x2 = (1U & 
                                              ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__s2) 
                                               ^ ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2) 
                                                  >> 0x0000000dU)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__a2 = (0x00001fffU 
                                              & ((0x00002000U 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2))
                                                  ? 
                                                 (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2))
                                                  : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__x4 = (1U & 
                                              ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__s4) 
                                               ^ ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4) 
                                                  >> 0x0000000dU)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__a4 = (0x00001fffU 
                                              & ((0x00002000U 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4))
                                                  ? 
                                                 (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4))
                                                  : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4)));
    if (vlSelfRef.fpga_hf__DOT__flite__DOT__fast) {
        vlSelfRef.fpga_hf__DOT__flite__DOT__slack = 
            ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
             >> 2U);
        vlSelfRef.fpga_hf__DOT__flite__DOT__d = vlSelfRef.fpga_hf__DOT__flite__DOT__d4;
    } else {
        vlSelfRef.fpga_hf__DOT__flite__DOT__slack = 
            ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
             >> 3U);
        vlSelfRef.fpga_hf__DOT__flite__DOT__d = vlSelfRef.fpga_hf__DOT__flite__DOT__d2;
    }
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__run) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
                if (vlSelfRef.fpga_hf__DOT__flite__DOT__samp) {
                    vlSelfRef.fpga_hf__DOT__flite__DOT__a_early 
                        = vlSelfRef.fpga_hf__DOT__flite__DOT__a_was;
                    if (((~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__got)) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_n) 
                            | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i)))) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__inv 
                            = vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i;
                        vlSelfRef.fpga_hf__DOT__flite__DOT__sel 
                            = vlSelfRef.fpga_hf__DOT__flite__DOT__half;
                    }
                }
                vlSelfRef.fpga_hf__DOT__flite__DOT__a_was 
                    = vlSelfRef.fpga_hf__DOT__flite__DOT__a;
            }
        }
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__a = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fast)
                                              ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a4)
                                              : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a2));
    if ((1U & ((((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff)) 
                 | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a)) 
                | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b)) 
               | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__sync)))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr = 0U;
    } else if ((1U & VL_REDXOR_8((0x18U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rt))))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr = (IData)(
                                                          (0U 
                                                           != (IData)(vlSelfRef.fpga_hf__DOT__rate)));
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_ok = 
        (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_deep_1)) 
          & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw) 
             >> 4U)) & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk) 
                           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk_1))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x = vlSelfRef.fpga_hf__DOT__adc_half;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sniff = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum = __Vdly__fpga_hf__DOT__sniff__DOT__x_sum_62;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_ram[__Vdly_Dim0__fpga_hf__DOT__sniff__DOT__x_ram_235] 
        = __Vdly_Val__fpga_hf__DOT__sniff__DOT__x_ram_234;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp = __Vdly__fpga_hf__DOT__sniff__DOT__x_wp_63;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cand = ((0x0060U 
                                                   < (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs)) 
                                                  & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                                                      > 
                                                      ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak) 
                                                       >> 2U)) 
                                                     & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw) 
                                                         == 
                                                         (1U 
                                                          & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                                                             >> 0x0000000cU))) 
                                                        & ((0x2cU 
                                                            <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since)) 
                                                           | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                                                              > 
                                                              (0x00000fffU 
                                                               & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last) 
                                                                   >> 2U) 
                                                                  + 
                                                                  ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last) 
                                                                   >> 1U))))))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_step = ((0x0030U 
                                                   < (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs)) 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                                                     > 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_peak) 
                                                      >> 2U)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__half = __Vdly__fpga_hf__DOT__flite__DOT__half_41;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__card_b = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sym) 
                                                   << 6U) 
                                                  | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rt = __Vdly__fpga_hf__DOT__sniff__DOT__rt_110;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn = ((5U 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_run)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cand));
    if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free) 
         | (0U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick)))) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s = 1U;
    } else if ((1U & (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn)))) {
        if ((0x0bU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held))) {
            vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s 
                = vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw;
        }
    }
    __Vdfg_Regularize_204 = (0x17U <= ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)
                                        ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run1)
                                        : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run0)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__srn = ((0x00fffffeU 
                                                & (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)
                                                     ? vlSelfRef.fpga_hf__DOT__flite__DOT__sr1
                                                     : vlSelfRef.fpga_hf__DOT__flite__DOT__sr0) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (~ 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d) 
                                                      >> 0x0000000dU))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__dim = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a) 
                                               < ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
                                                  >> 2U));
    vlSelfRef.fpga_hf__DOT__flite__DOT__big = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a) 
                                               > ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
                                                  << 2U));
    vlSelfRef.fpga_hf__DOT__flite__DOT__whole = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__a) 
                                                 > 
                                                 ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
                                                  >> 1U));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr_link = 
        ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
         | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr));
    if (((IData)(vlSelfRef.fpga_hf__DOT__rate_s2) == (IData)(vlSelfRef.fpga_hf__DOT__rate_s1))) {
        vlSelfRef.fpga_hf__DOT__rate = vlSelfRef.fpga_hf__DOT__rate_s2;
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph = (0x0000000fU 
                                                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt));
    __Vdfg_Regularize_207 = (0x0000003fU & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                             - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cx)) 
                                            >> 5U));
    fpga_hf__DOT__demod__DOT__rd_dx = (0x000007ffU 
                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                          - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_xp)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end 
        = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_low_q) 
           & (0U != (7U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                           >> 7U))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc = (0x000007ffU 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                                     - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base)));
    if (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff) {
        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
             & (0x0140U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))) {
            __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101 = 0U;
        } else if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
                    & (0x0060U <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))) {
            if ((((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10) 
                    | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15)) 
                   | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20) 
                      & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x))) 
                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active)) 
                 & (~ (7U == (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits) 
                                    >> 1U)))))) {
                __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101 
                    = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x) 
                       ^ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15));
            }
        }
        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a) 
             | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b))) {
            vlSelfRef.fpga_hf__DOT__sniff__DOT__locked = 1U;
            vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b 
                = vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b;
        } else if (vlSelfRef.fpga_hf__DOT__flite__DOT__sync) {
            vlSelfRef.fpga_hf__DOT__sniff__DOT__locked = 0U;
            vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b = 0U;
        }
        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a = 0U;
        if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
                      & (0x0140U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))))) {
            if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
                 & (0x0060U <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))) {
                if ((((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10) 
                        | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15)) 
                       | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20) 
                          & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x))) 
                      & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active)) 
                     & (~ (7U == (7U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits) 
                                        >> 1U)))))) {
                    __Vdly__fpga_hf__DOT__sniff__DOT__a_sh_103 
                        = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_two)
                            ? (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_new) 
                                << 8U) | (0x0000007fU 
                                          & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh) 
                                             >> 2U)))
                            : (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_new) 
                                << 8U) | (0x000000ffU 
                                          & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh) 
                                             >> 1U))));
                }
            }
            if ((1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall) 
                          & (0x0060U <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)))))) {
                if ((0x0140U != (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap))) {
                    if ((0x013fU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap))) {
                        if (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active) 
                             & ((((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x)) 
                                  & (8U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits))) 
                                 & (0x004cU == (0x00feU 
                                                & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh)))) 
                                | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x) 
                                    & (7U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits))) 
                                   & (0x0148U == (0x01fcU 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh))))))) {
                            vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a = 1U;
                        }
                    } else if ((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active) 
                                 & (9U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits))) 
                                & (0x016aU == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh)))) {
                        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a = 1U;
                    }
                }
            }
        }
        if ((2U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state))) {
            if ((1U & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state))) {
                if ((0x04c1U == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt))) {
                    if ((IData)(((0x0200U == (0x0201U 
                                              & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh))) 
                                 & ((5U == (0x000000ffU 
                                            & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh) 
                                               >> 1U))) 
                                    | (0x6aU == (0x000000ffU 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh) 
                                                    >> 1U))))))) {
                        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b = 1U;
                    }
                }
            }
        }
    } else {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__locked = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_b = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__poll_a = 0U;
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__sync = 0U;
    if (vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable) {
        if (vlSelfRef.fpga_hf__DOT__flite__DOT__run) {
            if (vlSelfRef.fpga_hf__DOT__flite__DOT__dv) {
                if (vlSelfRef.fpga_hf__DOT__flite__DOT__samp) {
                    if (((~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__got)) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_n) 
                            | (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i)))) {
                        vlSelfRef.fpga_hf__DOT__flite__DOT__sync = 1U;
                    }
                }
            }
        }
    }
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held = __Vdly__fpga_hf__DOT__sniff__DOT__b_held_88;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick = __Vdly__fpga_hf__DOT__sniff__DOT__b_kick_80;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw = __Vdly__fpga_hf__DOT__sniff__DOT__b_raw_72;
    vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt 
        = __Vdly__fpga_hf__DOT__demod__DOT__negedge_cnt_167;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cnear = 
        ((0U == (IData)(__Vdfg_Regularize_207)) | (0x3fU 
                                                   == (IData)(__Vdfg_Regularize_207)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swing = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dp) 
         & ((~ ((IData)(fpga_hf__DOT__demod__DOT__rd_dx) 
                >> 0x0000000aU)) & ((0U != (0x0000001fU 
                                            & ((IData)(fpga_hf__DOT__demod__DOT__rd_dx) 
                                               >> 5U))) 
                                    | (IData)(((0x0018U 
                                                == 
                                                (0x0018U 
                                                 & (IData)(fpga_hf__DOT__demod__DOT__rd_dx))) 
                                               & (0U 
                                                  != 
                                                  (7U 
                                                   & (IData)(fpga_hf__DOT__demod__DOT__rd_dx))))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_near = (
                                                   (0U 
                                                    == 
                                                    (0x0000001fU 
                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                        >> 6U))) 
                                                   | (0x1fU 
                                                      == 
                                                      (0x0000001fU 
                                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                                          >> 6U))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_sh = __Vdly__fpga_hf__DOT__sniff__DOT__b_sh_106;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_state = __Vdly__fpga_hf__DOT__sniff__DOT__b_state_107;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cnt = __Vdly__fpga_hf__DOT__sniff__DOT__b_cnt_105;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_sh = __Vdly__fpga_hf__DOT__sniff__DOT__a_sh_103;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_active = __Vdly__fpga_hf__DOT__sniff__DOT__a_active_100;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_bits = __Vdly__fpga_hf__DOT__sniff__DOT__a_bits_102;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_prev));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x = __Vdly__fpga_hf__DOT__sniff__DOT__a_last_x_101;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap = __Vdly__fpga_hf__DOT__sniff__DOT__a_gap_99;
    vlSelfRef.fpga_hf__DOT__flite__DOT__got = __Vdly__fpga_hf__DOT__flite__DOT__got_46;
    vlSelfRef.fpga_hf__DOT__flite__DOT__hit_n = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole) 
                                                 & ((0x0000b24dU 
                                                     == vlSelfRef.fpga_hf__DOT__flite__DOT__srn) 
                                                    & (IData)(__Vdfg_Regularize_204)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole) 
                                                 & ((IData)(__Vdfg_Regularize_204) 
                                                    & (0x00ff4db2U 
                                                       == vlSelfRef.fpga_hf__DOT__flite__DOT__srn)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__run = __Vdly__fpga_hf__DOT__flite__DOT__run_52;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_over = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s)) 
                                                  & (0x0640U 
                                                     == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_again = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_step) 
                                                   & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                                                       >> 0x0000000cU) 
                                                      & ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw)) 
                                                         & (0x0000003fU 
                                                            == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since)))));
    vlSelfRef.fpga_hf__DOT__rate_s2 = vlSelfRef.fpga_hf__DOT__rate_s1;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_was_long 
        = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet) 
           >= (0x04c0U >> (3U & (((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                  >> 2U) & (- (IData)((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)))))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cand = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_step) 
                                                  & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw) 
                                                      == 
                                                      (1U 
                                                       & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                                                          >> 0x0000000cU))) 
                                                     & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since) 
                                                         >= 
                                                         ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)
                                                           ? 
                                                          ((3U 
                                                            == 
                                                            (3U 
                                                             & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                                                >> 2U)))
                                                            ? 0x0cU
                                                            : 
                                                           ((2U 
                                                             == 
                                                             (3U 
                                                              & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                                                 >> 2U)))
                                                             ? 0x1aU
                                                             : 0x2cU))
                                                           : 0x2cU)) 
                                                        | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs) 
                                                           > 
                                                           (0x00000fffU 
                                                            & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last) 
                                                                >> 2U) 
                                                               + 
                                                               ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last) 
                                                                >> 1U)))))));
    vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr 
        = (3U & (((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                  >> 2U) & (- (IData)(((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b)) 
                                       & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr))))));
    if ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__hp_T = vlSelfRef.fpga_hf__DOT__demod__DOT__hp_Tn;
    }
    vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag 
        = (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                 & (- (IData)((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)))));
    fpga_hf__DOT__demod__DOT__rd_ph = (0x0000000fU 
                                       & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt) 
                                             + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tgt = (3U 
                                                  & (((0x18U 
                                                       > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rail_gap)) 
                                                      & (4U 
                                                         != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl)))
                                                      ? 
                                                     (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl) 
                                                       - (IData)(1U)) 
                                                      & (- (IData)(
                                                                   (0U 
                                                                    != (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl)))))
                                                      : 
                                                     (((0x0000000fU 
                                                        & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tw) 
                                                           - 
                                                           ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tw) 
                                                            >> 1U))) 
                                                       > (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))
                                                       ? 2U
                                                       : 1U)));
    fpga_hf__DOT__demod__DOT__hp_wi = (1U ^ (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                              >> 3U) 
                                             ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si)));
    fpga_hf__DOT__demod__DOT__hp_wq = (1U & (~ (VL_REDXOR_4(
                                                            (0x0cU 
                                                             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) 
                                                ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i = 
        (0x00007fffU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_i) 
                        + ((1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                  >> 3U)) + ((- (IData)(
                                                        (1U 
                                                         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                                            >> 3U)))) 
                                             ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q = 
        (0x00007fffU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_acc_q) 
                        + ((1U & VL_REDXOR_32((3U & 
                                               ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                                >> 2U)))) 
                           + ((- (IData)((1U & VL_REDXOR_32(
                                                            (3U 
                                                             & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                                                >> 2U)))))) 
                              ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sw0 = ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swq)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swing));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10 = ((0x0060U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x00a0U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15 = ((0x00a0U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x00e0U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20 = ((0x00e0U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x0120U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__dv = (0U == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__div));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_turn = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_run) 
                                                   == 
                                                   (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
                                                     & (0x0cU 
                                                        == 
                                                        (0x0cU 
                                                         & (IData)(vlSelfRef.fpga_hf__DOT__rate))))
                                                     ? 2U
                                                     : 5U)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_cand));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_wmin = (
                                                   (3U 
                                                    == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
                                                    ? 0x0aU
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
                                                     ? 0x14U
                                                     : 0x23U));
    if ((0U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah 
            = vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level;
        vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active 
            = (1U & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet) 
                        >> 8U)));
    } else {
        vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah 
            = vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah;
        vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active 
            = (1U & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm));
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last = (
                                                   (2U 
                                                    == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))
                                                    ? 1U
                                                    : 
                                                   (7U 
                                                    & (3U 
                                                       | (- (IData)(
                                                                    (1U 
                                                                     != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e8 = ((4U 
                                                  & ((~ 
                                                      ((IData)(fpga_hf__DOT__demod__DOT__rd_ph) 
                                                       >> 2U)) 
                                                     << 2U)) 
                                                 | (3U 
                                                    & (IData)(fpga_hf__DOT__demod__DOT__rd_ph)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e = ((0x00000030U 
                                                 & ((- (IData)(
                                                               (1U 
                                                                & (((IData)(fpga_hf__DOT__demod__DOT__rd_ph) 
                                                                    - (IData)(7U)) 
                                                                   >> 3U)))) 
                                                    << 4U)) 
                                                | (0x0000000fU 
                                                   & ((IData)(fpga_hf__DOT__demod__DOT__rd_ph) 
                                                      - (IData)(7U))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_nxt = 
        ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tgt)) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_cur = 
        ((1U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tgt)) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_blk = 
        ((2U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tgt)) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end));
    fpga_hf__DOT__demod__DOT__hp_s = (0x000007ffU & 
                                      (((IData)(fpga_hf__DOT__demod__DOT__hp_wi) 
                                        & (IData)(fpga_hf__DOT__demod__DOT__hp_wq))
                                        ? (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x)
                                        : ((- (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x)) 
                                           & (- (IData)(
                                                        (1U 
                                                         & (~ 
                                                            ((IData)(fpga_hf__DOT__demod__DOT__hp_wi) 
                                                             | (IData)(fpga_hf__DOT__demod__DOT__hp_wq)))))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri = (0x0001ffffU 
                                                 & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ai 
                                                    + 
                                                    VL_EXTENDS_II(17,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i))));
    fpga_hf__DOT__demod__DOT__hb_i = ((0x00008000U 
                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i) 
                                          << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i));
    fpga_hf__DOT__demod__DOT__iq_w_i = (0x0000ffffU 
                                        & (VL_EXTENDS_II(16,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i)) 
                                           + VL_EXTENDS_II(16,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_blk_i))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq = (0x0001ffffU 
                                                 & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_aq 
                                                    + 
                                                    VL_EXTENDS_II(17,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q))));
    fpga_hf__DOT__demod__DOT__hb_q = ((0x00008000U 
                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q) 
                                          << 1U)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q));
    fpga_hf__DOT__demod__DOT__iq_w_q = (0x0000ffffU 
                                        & (VL_EXTENDS_II(16,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q)) 
                                           + VL_EXTENDS_II(16,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_blk_q))));
    if (vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last_x) {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__a_two = 
            ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15) 
             | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20));
        vlSelfRef.fpga_hf__DOT__sniff__DOT__a_new = 
            ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10) 
             | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20));
    } else {
        vlSelfRef.fpga_hf__DOT__sniff__DOT__a_two = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__a_new = vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15;
    }
    vlSelfRef.fpga_hf__DOT__flite__DOT__div = __Vdly__fpga_hf__DOT__flite__DOT__div_14;
    vlSelfRef.fpga_hf__DOT__rate_s1 = (((IData)(vlSelfRef.fpga_hf__DOT__sc_rate_rdr) 
                                        << 2U) | (IData)(vlSelfRef.fpga_hf__DOT__sc_rate_tag));
    vlSelfRef.fpga_hf__DOT__demod__DOT__reader_level 
        = (1U & ((0U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
                  ? ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
                      ? (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_s848) 
                            | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ev848)))
                      : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d))
                  : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rdr_ah)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__soft_a = ((~ 
                                                   ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                    | ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
                                                       | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)))) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__locked));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__word_106 = 
        ((((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)
            ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_106)
            : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_data)) 
          << 0x0000000cU) | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp0) 
                              << 0x0000000bU) | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp1) 
                                                  << 0x0000000aU) 
                                                 | ((IData)(vlSelfRef.fpga_hf__DOT__type_c)
                                                     ? 
                                                    (0x00000100U 
                                                     | (((IData)(vlSelfRef.fpga_hf__DOT__c_start) 
                                                         << 7U) 
                                                        | (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fast) 
                                                            << 6U) 
                                                           | (IData)(vlSelfRef.fpga_hf__DOT__c_bits))))
                                                     : 
                                                    (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                      & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__locked))
                                                      ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__card_b)
                                                      : 
                                                     (0x00000200U 
                                                      | (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__locked) 
                                                          << 4U) 
                                                         | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_data) 
                                                            & (- (IData)(
                                                                         ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active)) 
                                                                          & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__locked))))))))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rdr = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b)
                                                   ? 
                                                  ((~ 
                                                    ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                                                     >> 1U)) 
                                                   & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_eof) 
                                                      | (0U 
                                                         == 
                                                         (3U 
                                                          & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet) 
                                                             >> 9U)))))
                                                   : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__reader_active));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly_t = 
        (0x0000007fU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly) 
                        - VL_EXTENDS_II(7,6, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_e))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_dip = 
        (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_m_blk) 
          | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rl_blk) 
             | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_sr_dip) 
                & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_blk) 
                   & ((~ (0U != (3U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                       >> 8U)))) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_lo_cur)))))) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_ok));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_Tn = (0x00003fffU 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_T) 
                                                    + 
                                                    ((0x00003800U 
                                                      & ((- (IData)(
                                                                    (1U 
                                                                     & ((IData)(fpga_hf__DOT__demod__DOT__hp_s) 
                                                                        >> 0x0000000aU)))) 
                                                         << 0x0000000bU)) 
                                                     | (IData)(fpga_hf__DOT__demod__DOT__hp_s))));
    if ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn))) {
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bi = 
            ((0x00018000U & ((- (IData)((1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i) 
                                               >> 0x0000000eU)))) 
                             << 0x0000000fU)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i));
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bq = 
            ((0x00018000U & ((- (IData)((1U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q) 
                                               >> 0x0000000eU)))) 
                             << 0x0000000fU)) | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q));
    } else {
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bi = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_ri;
        vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bq = vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rq;
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp = (0x0001ffffU 
                                                  & (((0x0000ffffU 
                                                       & (- (IData)(
                                                                    (1U 
                                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_q) 
                                                                        >> 0x0000000eU))))) 
                                                      ^ (IData)(fpga_hf__DOT__demod__DOT__hb_q)) 
                                                     + 
                                                     ((0x0000ffffU 
                                                       & (- (IData)(
                                                                    (1U 
                                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_cur_i) 
                                                                        >> 0x0000000eU))))) 
                                                      ^ (IData)(fpga_hf__DOT__demod__DOT__hb_i))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p = (0x0001ffffU 
                                                & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si)
                                                     ? 
                                                    (- 
                                                     VL_EXTENDS_II(17,16, (IData)(fpga_hf__DOT__demod__DOT__hb_i)))
                                                     : 
                                                    VL_EXTENDS_II(17,16, (IData)(fpga_hf__DOT__demod__DOT__hb_i))) 
                                                   + 
                                                   ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq)
                                                     ? 
                                                    (- 
                                                     VL_EXTENDS_II(17,16, (IData)(fpga_hf__DOT__demod__DOT__hb_q)))
                                                     : 
                                                    VL_EXTENDS_II(17,16, (IData)(fpga_hf__DOT__demod__DOT__hb_q)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag = (0x0001ffffU 
                                                  & ((0x0000ffffU 
                                                      & ((IData)(fpga_hf__DOT__demod__DOT__iq_w_q) 
                                                         ^ 
                                                         (- (IData)(
                                                                    (1U 
                                                                     & ((IData)(fpga_hf__DOT__demod__DOT__iq_w_q) 
                                                                        >> 0x0000000fU)))))) 
                                                     + 
                                                     (0x0000ffffU 
                                                      & ((IData)(fpga_hf__DOT__demod__DOT__iq_w_i) 
                                                         ^ 
                                                         (- (IData)(
                                                                    (1U 
                                                                     & ((IData)(fpga_hf__DOT__demod__DOT__iq_w_i) 
                                                                        >> 0x0000000fU))))))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__samp = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__dv) 
                                                & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run) 
                                                   & (0U 
                                                      == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__lock2 = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__dv) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__x2) 
                                                    & ((0x0fU 
                                                        == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__ok2)) 
                                                       & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fit2))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__lock4 = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__dv) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__x4) 
                                                    & ((0x17U 
                                                        == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__ok4)) 
                                                       & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__fit4))));
    fpga_hf__DOT__demod__DOT__hp_d = (0x00003fffU & 
                                      ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_Tn) 
                                       - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_ring
                                                 [vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph])));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_strong = 
        (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp 
         > (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl 
            << 3U));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum = (0x0003ffffU 
                                                  & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp 
                                                     + 
                                                     VL_EXTENDS_II(18,17, vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p)));
    vlSelfRef.__Vdfg_Regularize_203 = (1U & ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))
                                              ? ((IData)(fpga_hf__DOT__demod__DOT__hp_d) 
                                                 >> 0x0000000dU)
                                              : ((vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum 
                                                  >> 0x00000011U) 
                                                 | (0U 
                                                    == vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false = 
        ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
         & ((~ ((IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag) 
                >> 1U)) & ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c)) 
                           & ((~ (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p 
                                  >> 0x00000010U)) 
                              & (1U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn))))));
    fpga_hf__DOT__demod__DOT__iq_pk = ((vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag 
                                        > fpga_hf__DOT__demod__DOT__iq_pk_a)
                                        ? vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag
                                        : fpga_hf__DOT__demod__DOT__iq_pk_a);
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next = (
                                                   (0x00004000U 
                                                    & ((IData)(fpga_hf__DOT__demod__DOT__hp_d) 
                                                       << 1U)) 
                                                   | (IData)(fpga_hf__DOT__demod__DOT__hp_d));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p = 
        (0x0001ffffU & ((fpga_hf__DOT__demod__DOT__iq_pk 
                         >> 3U) + (fpga_hf__DOT__demod__DOT__iq_pk 
                                   >> 1U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_lo = (0x0000ffffU 
                                                 & (VL_EXTENDS_II(16,15, (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next)) 
                                                    + 
                                                    (0x00003fffU 
                                                     & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_A) 
                                                        >> 1U))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_pres = (1U 
                                                   & (((0x00007fffU 
                                                        & ((- (IData)(
                                                                      (1U 
                                                                       & ((IData)(fpga_hf__DOT__demod__DOT__hp_d) 
                                                                          >> 0x0000000dU)))) 
                                                           ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_next))) 
                                                       + 
                                                       ((1U 
                                                         & ((IData)(fpga_hf__DOT__demod__DOT__hp_d) 
                                                            >> 0x0000000dU)) 
                                                        + 
                                                        (0x00007fffU 
                                                         & (~ 
                                                            ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_A) 
                                                             >> 2U))))) 
                                                      >> 0x0000000fU));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_di = (1U 
                                                 & ((IData)(vlSelfRef.__Vdfg_Regularize_203) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si) 
                                                     ^ 
                                                     (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bi 
                                                      >> 0x00000010U))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_dq = (1U 
                                                 & ((IData)(vlSelfRef.__Vdfg_Regularize_203) 
                                                    ^ 
                                                    ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq) 
                                                     ^ 
                                                     (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_bq 
                                                      >> 0x00000010U))));
}

void Vfpga_hf___024root___nba_comb__TOP__0(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___nba_comb__TOP__0\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__iq_thr_lo;
    fpga_hf__DOT__demod__DOT__iq_thr_lo = 0;
    IData/*16:0*/ fpga_hf__DOT__demod__DOT__iq_thr_f;
    fpga_hf__DOT__demod__DOT__iq_thr_f = 0;
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__iq_thr_qt;
    fpga_hf__DOT__demod__DOT__iq_thr_qt = 0;
    // Body
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_weak = (IData)(
                                                          ((0U 
                                                            == 
                                                            (0x0001ffc0U 
                                                             & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl)) 
                                                           & ((0x0000003fU 
                                                               & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl) 
                                                              < (IData)(vlSelfRef.fpga_hf__DOT__threshold_high))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present 
        = (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp 
           > ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))
               ? ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                  << 1U) : vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl));
    fpga_hf__DOT__demod__DOT__iq_thr_lo = ((~ (0U != 
                                               (0x000001ffU 
                                                & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p 
                                                   >> 8U)))) 
                                           & ((0x000000ffU 
                                               & vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p) 
                                              < ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                                                 << 2U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f 
        = ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
               >> 0x0000000aU)) & ((0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)) 
                                   > ((IData)(vlSelfRef.fpga_hf__DOT__threshold) 
                                      << 3U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                  | (0U 
                                                     != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) 
                                                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
    fpga_hf__DOT__demod__DOT__iq_thr_f = ((IData)(fpga_hf__DOT__demod__DOT__iq_thr_lo)
                                           ? ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                                              << 2U)
                                           : vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p);
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above = 
        (((0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)) 
          > ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak) 
             >> 1U)) & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f));
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on) 
         & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age) 
                >> 0x0000000eU)) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                                    >> 1U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_push = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on) 
         & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_rdr)) 
            & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_go)) 
               & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt)) 
                  & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_false)) 
                     & ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))
                         ? ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag)) 
                            & ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)) 
                               & (0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_sc))))
                         : ((0x0fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph)) 
                            & ((3U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st)) 
                               & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_gn) 
                                  == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_last))))))))));
    fpga_hf__DOT__demod__DOT__iq_thr_qt = (fpga_hf__DOT__demod__DOT__iq_thr_f 
                                           < (0x0001ffffU 
                                              & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet 
                                                 << 1U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src = 
        ((0xffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold)) 
         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg) 
            & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip)
                ? (IData)(((0x03fcU == (0x03fcU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x))) 
                           & (0x13U <= (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))))
                : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_new = ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy)) 
                                                 & ((~ 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step) 
                                                      >> 0x0000000bU)) 
                                                    & ((0x0018U 
                                                        < 
                                                        (0x000007ffU 
                                                         & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step))) 
                                                       & (((0x000007ffU 
                                                            & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step)) 
                                                           > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_min)) 
                                                          & (0U 
                                                             == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait))))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_card) 
                                                     & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start = 
        ((~ ((~ (IData)(((0U == (0x0001ff00U & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl)) 
                         & ((0x000000ffU & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl) 
                            < (0x000000ffU & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak) 
                                              >> 2U)))))) 
             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy))) 
         & ((0U != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr))
             ? (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_start)
             : ((0xffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold)) 
                & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg) 
                   & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip)
                        ? (IData)(((0x03fcU == (0x03fcU 
                                                & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x))) 
                                   & (0x13U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))))
                        : ((0x0eU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_run)) 
                           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above))) 
                      | ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f) 
                            & ((0x0000003fU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb)) 
                               & ((0x0eU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf)) 
                                  & (((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                          >> 0x0000000aU)) 
                                      & ((0x0000001fU 
                                          & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
                                             >> 5U)) 
                                         >= (IData)(vlSelfRef.fpga_hf__DOT__threshold))) 
                                     | ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq) 
                                        >> 4U)))))))))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_fill = (IData)(
                                                          (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans) 
                                                            >> 2U) 
                                                           & (~ 
                                                              ((IData)(fpga_hf__DOT__demod__DOT__iq_thr_lo) 
                                                               | (IData)(fpga_hf__DOT__demod__DOT__iq_thr_qt)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_mag = 
        ((vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
          > (0x0001ffffU & ((IData)(fpga_hf__DOT__demod__DOT__iq_thr_qt)
                             ? (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet 
                                << 1U) : fpga_hf__DOT__demod__DOT__iq_thr_f))) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_ok));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute_q));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start) 
                                                    & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                                                       & (0U 
                                                          == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_back 
        = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip) 
            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src)) 
           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp));
}

void Vfpga_hf___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

void Vfpga_hf___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

#ifdef VL_DEBUG
void Vfpga_hf___024root___eval_debug_assertions(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_debug_assertions\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if (VL_UNLIKELY(((vlSelfRef.ck_1356meg & 0xfeU)))) {
        Verilated::overWidthError("ck_1356meg");
    }
    if (VL_UNLIKELY(((vlSelfRef.spck & 0xfeU)))) {
        Verilated::overWidthError("spck");
    }
    if (VL_UNLIKELY(((vlSelfRef.ncs & 0xfeU)))) {
        Verilated::overWidthError("ncs");
    }
    if (VL_UNLIKELY(((vlSelfRef.mosi & 0xfeU)))) {
        Verilated::overWidthError("mosi");
    }
    if (VL_UNLIKELY(((vlSelfRef.ssp_dout & 0xfeU)))) {
        Verilated::overWidthError("ssp_dout");
    }
    if (VL_UNLIKELY(((vlSelfRef.ce & 0xfeU)))) {
        Verilated::overWidthError("ce");
    }
    if (VL_UNLIKELY(((vlSelfRef.adc_d10 & 0xfc00U)))) {
        Verilated::overWidthError("adc_d10");
    }
}
#endif  // VL_DEBUG
