// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vfpga_hf.h for the primary calling header

#include "Vfpga_hf__pch.h"

VL_ATTR_COLD void Vfpga_hf___024root___eval_static__TOP(Vfpga_hf___024root* vlSelf);

VL_ATTR_COLD void Vfpga_hf___024root___eval_static(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_static\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    Vfpga_hf___024root___eval_static__TOP(vlSelf);
    vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__0 
        = vlSelfRef.ck_1356meg;
    vlSelfRef.__Vtrigprevexpr___TOP__spck__0 = vlSelfRef.spck;
    vlSelfRef.__Vtrigprevexpr___TOP__ncs__0 = vlSelfRef.ncs;
    vlSelfRef.__Vtrigprevexpr___TOP__adc_d__0 = vlSelfRef.adc_d;
    vlSelfRef.__Vtrigprevexpr___TOP__mosi__0 = vlSelfRef.mosi;
    vlSelfRef.__Vtrigprevexpr___TOP__ssp_dout__0 = vlSelfRef.ssp_dout;
    vlSelfRef.__Vtrigprevexpr___TOP__ce__0 = vlSelfRef.ce;
    vlSelfRef.__Vtrigprevexpr___TOP__adc_d10__0 = vlSelfRef.adc_d10;
    vlSelfRef.__Vtrigprevexpr___TOP__spck__1 = vlSelfRef.spck;
    vlSelfRef.__Vtrigprevexpr___TOP__ncs__1 = vlSelfRef.ncs;
    vlSelfRef.__Vtrigprevexpr___TOP__ck_1356meg__1 
        = vlSelfRef.ck_1356meg;
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_initial(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_initial\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i;
        __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i = 0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi;
        __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi = 0;
        vlSelfRef.miso = 0U;
        vlSelfRef.pwr_lo = 0U;
        vlSelfRef.pwr_hi = 0U;
        vlSelfRef.pwr_oe1 = 0U;
        vlSelfRef.pwr_oe2 = 0U;
        vlSelfRef.pwr_oe4 = 0U;
        vlSelfRef.dbg = 0U;
        vlSelfRef.fpga_hf__DOT__flite__DOT__sync = 0U;
        vlSelfRef.fpga_hf__DOT__flite__DOT__push = 0U;
        vlSelfRef.fpga_hf__DOT__flite__DOT__push_bit = 0U;
        vlSelfRef.fpga_hf__DOT__flite__DOT__fast = 0U;
        __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i = 0U;
        while (VL_GTS_III(32, 0x00000100U, __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i)) {
            vlSelfRef.fpga_hf__DOT__flite__DOT__ml[(0x000000ffU 
                                                    & __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i)] = 0U;
            __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP_fpga_hf__DOT__flite__DOT__i);
        }
        vlSelfRef.fpga_hf__DOT__sniff__DOT__locked = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b = 0U;
        vlSelfRef.ssp_frame = 0U;
        vlSelfRef.ssp_clk = 0U;
        __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi = 0U;
        while (VL_GTS_III(32, 0x00000100U, __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi)) {
            vlSelfRef.fpga_hf__DOT__sniff__DOT__x_ram[(0x000000ffU 
                                                       & __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi)] = 0U;
            __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP_fpga_hf__DOT__sniff__DOT__xi);
        }
        vlSelfRef.fpga_hf__DOT__sniff__DOT__rt = 0U;
        vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vfpga_hf___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in);
VL_ATTR_COLD void Vfpga_hf___024root___stl_sequent__TOP__0(Vfpga_hf___024root* vlSelf);

VL_ATTR_COLD bool Vfpga_hf___024root___eval_stl(Vfpga_hf___024root* vlSelf, CData/*0:0*/ firstIteration) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_stl\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VstlExecute;
    // Body
    vlSelfRef.__VstlTriggered[0U] = ((0xfffffffffffffffeULL 
                                      & vlSelfRef.__VstlTriggered[0U]) 
                                     | (IData)((IData)(firstIteration)));
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vfpga_hf___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
    }
#endif
    __VstlExecute = Vfpga_hf___024root___trigger_anySet__stl(vlSelfRef.__VstlTriggered);
    if (__VstlExecute) {
        {
            // Inlined CFunc: _eval_body__stl
            if ((1ULL & vlSelfRef.__VstlTriggered[0U])) {
                Vfpga_hf___024root___stl_sequent__TOP__0(vlSelf);
            }
        }
    }
    return (__VstlExecute);
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__stl(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__stl\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vfpga_hf___024root___dump_triggers__stl(vlSelfRef.__VstlTriggered, "stl"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__ico(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__ico\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vfpga_hf___024root___dump_triggers__ico(vlSelfRef.__VicoTriggered, "ico"s);
#endif
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__act(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__act\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vfpga_hf___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__nba(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__nba\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
#ifdef VL_DEBUG
    Vfpga_hf___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__obs(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__obs\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_dump_triggers__react(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_dump_triggers__react\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_final(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_final\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vfpga_hf___024root___eval_static__TOP(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___eval_static__TOP\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.pwm_duty = 0x0800U;
    vlSelfRef.fpga_hf__DOT__conf_word = 0x01ffU;
    vlSelfRef.fpga_hf__DOT__threshold = 7U;
    vlSelfRef.fpga_hf__DOT__threshold_high = 0x14U;
    vlSelfRef.fpga_hf__DOT__sc_rate_tag = 0U;
    vlSelfRef.fpga_hf__DOT__sc_rate_rdr = 0U;
    vlSelfRef.fpga_hf__DOT__sc_toggle = 0U;
    vlSelfRef.fpga_hf__DOT__rate_s1 = 0U;
    vlSelfRef.fpga_hf__DOT__rate_s2 = 0U;
    vlSelfRef.fpga_hf__DOT__rate = 0U;
    vlSelfRef.fpga_hf__DOT__type_c = 0U;
    vlSelfRef.fpga_hf__DOT__c_start = 0U;
    vlSelfRef.fpga_hf__DOT__c_bits = 1U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__div = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__tot = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__now = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__wp = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__rq = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__part = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__d2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__d4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__dv = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__s2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__s4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__iv2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__iv4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__pk2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__pk4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__lp2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__lp4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__ok2 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__ok4 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__run = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__lvl = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__tmr = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__late = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__a_was = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__a_early = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__s_was = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__peak = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__vote = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__half = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__sr0 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__sr1 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__got = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__sel = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__inv = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__faint = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__loud = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__run0 = 0U;
    vlSelfRef.fpga_hf__DOT__flite__DOT__run1 = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_106 = 0x0fU;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_in = 0ULL;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_old = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_sum = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_wp = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_then = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_now = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_raw = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_held = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_held = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_low = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_rail = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cap = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_peak = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_peak = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fade = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_idle = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_card = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute_q = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_last = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_last = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_since = 0x3fU;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since = 0x3fU;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_run = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_run = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_arun = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_kick = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_step = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_peak = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_wait = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_idle = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__f_min = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp0 = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_smp1 = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet = 0x0400U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_eof = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_long = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_done = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_wait = 0x1000U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_run = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__u_push = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_rd = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag = 1U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_lv = 0xffU;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__q_amp = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__pinned = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__pin_all = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sh = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_exp = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_n = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_norm = 0U;
    vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_lock = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base = 0x01c0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_runf = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qb = 0x3fU;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tq = 0x10U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_one = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah = 1U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dp = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qs = 0x3fU;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo = 0xffU;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swq = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__ab_quiet = 0x0100U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_tclip = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_deep = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold = 0xffU;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_last_deep = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dl = 4U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw = 0x10U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_j = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hp_T = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hunt = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_hi = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_c = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist = 0xffffffffU;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_dq = 1U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_s848 = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rep = 0U;
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_side = 0U;
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__stl(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(Vfpga_hf___024root___trigger_anySet__stl(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD bool Vfpga_hf___024root___trigger_anySet__stl(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___trigger_anySet__stl\n"); );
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

VL_ATTR_COLD void Vfpga_hf___024root___stl_sequent__TOP__0(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___stl_sequent__TOP__0\n"); );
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
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__iq_thr_lo;
    fpga_hf__DOT__demod__DOT__iq_thr_lo = 0;
    IData/*16:0*/ fpga_hf__DOT__demod__DOT__iq_thr_f;
    fpga_hf__DOT__demod__DOT__iq_thr_f = 0;
    CData/*0:0*/ fpga_hf__DOT__demod__DOT__iq_thr_qt;
    fpga_hf__DOT__demod__DOT__iq_thr_qt = 0;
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
    // Body
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans5 = (IData)(
                                                          (5U 
                                                           == 
                                                           (5U 
                                                            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ans))));
    vlSelfRef.adc_clk = vlSelfRef.ck_1356meg;
    vlSelfRef.ssp_din = (1U & ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__to_arm) 
                               >> 0x0000000fU));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr_link = 
        ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr) 
         | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hdr));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_weak = (IData)(
                                                          ((0U 
                                                            == 
                                                            (0x0001ffc0U 
                                                             & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl)) 
                                                           & ((0x0000003fU 
                                                               & vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl) 
                                                              < (IData)(vlSelfRef.fpga_hf__DOT__threshold_high))));
    vlSelfRef.fpga_hf__DOT__flite__DOT__add = (0x0000ffffU 
                                               & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__part) 
                                                  + (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__rq)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__neg = (0x0000ffffU 
                                               & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__now) 
                                                  - 
                                                  ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__rq) 
                                                   << 1U)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_over = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s)) 
                                                  & (0x0640U 
                                                     == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_same)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_fall = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_s)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_b_prev));
    vlSelfRef.fpga_hf__DOT__flite__DOT__samp = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__dv) 
                                                & ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run) 
                                                   & (0U 
                                                      == (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__tmr))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_was_long 
        = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_quiet) 
           >= (0x04c0U >> (3U & (((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                                  >> 2U) & (- (IData)((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)))))));
    __Vdfg_Regularize_207 = (0x0000003fU & (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                             - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cx)) 
                                            >> 5U));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d10 = ((0x0060U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x00a0U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__x2 = (1U & 
                                              ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__s2) 
                                               ^ ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2) 
                                                  >> 0x0000000dU)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__x4 = (1U & 
                                              ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__s4) 
                                               ^ ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d4) 
                                                  >> 0x0000000dU)));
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
    fpga_hf__DOT__demod__DOT__rd_dx = (0x000007ffU 
                                       & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                          - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_xp)));
    fpga_hf__DOT__demod__DOT__rd_ph = (0x0000000fU 
                                       & ((IData)(1U) 
                                          + ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__negedge_cnt) 
                                             + (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d15 = ((0x00a0U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x00e0U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_d20 = ((0x00e0U 
                                                  <= (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)) 
                                                 & (0x0120U 
                                                    > (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_gap)));
    __Vdfg_Regularize_204 = (0x17U <= ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)
                                        ? (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run1)
                                        : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__run0)));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level 
        = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_s) 
           | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cap));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_on_ok = 
        (((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_deep_1)) 
          & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_qw) 
             >> 4U)) & (~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk) 
                           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_blk_1))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d = 
        (1U & (vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hist 
               >> (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dly)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_dip_end 
        = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_low_q) 
           & (0U != (7U & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                           >> 7U))));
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
    vlSelfRef.fpga_hf__DOT__flite__DOT__a2 = (0x00001fffU 
                                              & ((0x00002000U 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2))
                                                  ? 
                                                 (~ (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2))
                                                  : (IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d2)));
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
        vlSelfRef.fpga_hf__DOT__flite__DOT__a = vlSelfRef.fpga_hf__DOT__flite__DOT__a4;
    } else {
        vlSelfRef.fpga_hf__DOT__flite__DOT__slack = 
            ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__lvl) 
             >> 3U);
        vlSelfRef.fpga_hf__DOT__flite__DOT__d = vlSelfRef.fpga_hf__DOT__flite__DOT__d2;
        vlSelfRef.fpga_hf__DOT__flite__DOT__a = vlSelfRef.fpga_hf__DOT__flite__DOT__a2;
    }
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm) 
                                                 | (0x000000ffU 
                                                    == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_qo)));
    fpga_hf__DOT__demod__DOT__hp_wi = (1U ^ (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph) 
                                              >> 3U) 
                                             ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_si)));
    fpga_hf__DOT__demod__DOT__hp_wq = (1U & (~ (VL_REDXOR_4(
                                                            (0x0cU 
                                                             & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph))) 
                                                ^ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sq))));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__x_abs = (0x00000fffU 
                                                 & ((0x00001000U 
                                                     & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff))
                                                     ? 
                                                    (~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff))
                                                     : (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff)));
    fpga_hf__DOT__demod__DOT__iq_pk_a = ((vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1 
                                          > vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak)
                                          ? vlSelfRef.fpga_hf__DOT__demod__DOT__iq_mag_1
                                          : vlSelfRef.fpga_hf__DOT__demod__DOT__iq_peak);
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff 
        = ((IData)(vlSelfRef.ce) & (0x0180U == (0x01c0U 
                                                & (IData)(vlSelfRef.fpga_hf__DOT__conf_word))));
    vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr 
        = (3U & (((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                  >> 2U) & (- (IData)(((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b)) 
                                       & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr))))));
    vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag 
        = (3U & ((IData)(vlSelfRef.fpga_hf__DOT__rate) 
                 & (- (IData)((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__hbr)))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc = (0x000007ffU 
                                                  & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x) 
                                                     - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_base)));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_cnear = 
        ((0U == (IData)(__Vdfg_Regularize_207)) | (0x3fU 
                                                   == (IData)(__Vdfg_Regularize_207)));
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
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_fall = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_level)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__rd_a_prev));
    vlSelfRef.fpga_hf__DOT__flite__DOT__srn = ((0x00fffffeU 
                                                & (((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__half)
                                                     ? vlSelfRef.fpga_hf__DOT__flite__DOT__sr1
                                                     : vlSelfRef.fpga_hf__DOT__flite__DOT__sr0) 
                                                   << 1U)) 
                                               | (1U 
                                                  & (~ 
                                                     ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__d) 
                                                      >> 0x0000000dU))));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ev848 = 
        ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rep) 
             | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_d))) 
         & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_lvl_dq));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__card_b = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__lv_sym) 
                                                   << 6U) 
                                                  | (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__q_tag));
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
    vlSelfRef.fpga_hf__DOT____Vcellinp__flite__enable 
        = ((IData)(vlSelfRef.fpga_hf__DOT__conf_word) 
           & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on = (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__type_b) 
                                                  | (0U 
                                                     != (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))) 
                                                 & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_in_sniff));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f 
        = ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc) 
               >> 0x0000000aU)) & ((0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)) 
                                   > ((IData)(vlSelfRef.fpga_hf__DOT__threshold) 
                                      << 3U)));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sw0 = ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swq)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_swing));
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
    vlSelfRef.fpga_hf__DOT__sniff__DOT__a_turn = ((5U 
                                                   == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_run)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__a_cand));
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_again = ((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_step) 
                                                   & (((IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__x_diff) 
                                                       >> 0x0000000cU) 
                                                      & ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_raw)) 
                                                         & (0x0000003fU 
                                                            == (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_since)))));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__tag_busy = 
        ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_on) 
         & ((~ ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_age) 
                >> 0x0000000eU)) & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st) 
                                    >> 1U)));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above = 
        (((0x000003ffU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_exc)) 
          > ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_peak) 
             >> 1U)) & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above_f));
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
    vlSelfRef.fpga_hf__DOT__flite__DOT__hit_n = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole) 
                                                 & ((0x0000b24dU 
                                                     == vlSelfRef.fpga_hf__DOT__flite__DOT__srn) 
                                                    & (IData)(__Vdfg_Regularize_204)));
    vlSelfRef.fpga_hf__DOT__flite__DOT__hit_i = ((IData)(vlSelfRef.fpga_hf__DOT__flite__DOT__whole) 
                                                 & ((IData)(__Vdfg_Regularize_204) 
                                                    & (0x00ff4db2U 
                                                       == vlSelfRef.fpga_hf__DOT__flite__DOT__srn)));
    fpga_hf__DOT__demod__DOT__hp_d = (0x00003fffU & 
                                      ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_Tn) 
                                       - (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hp_ring
                                                 [vlSelfRef.fpga_hf__DOT__demod__DOT__iq_ph])));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src = 
        ((0xffU == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_hold)) 
         & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_sg) 
            & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip)
                ? (IData)(((0x03fcU == (0x03fcU & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_x))) 
                           & (0x13U <= (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_rr))))
                : (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_above))));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_strong = 
        (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp 
         > (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl 
            << 3U));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_present 
        = (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_amp 
           > ((0U == (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__hb_st))
               ? ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                  << 1U) : vlSelfRef.fpga_hf__DOT__demod__DOT__hb_lvl));
    vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum = (0x0003ffffU 
                                                  & (vlSelfRef.fpga_hf__DOT__demod__DOT__hb_grp 
                                                     + 
                                                     VL_EXTENDS_II(18,17, vlSelfRef.fpga_hf__DOT__demod__DOT__hb_p)));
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
    vlSelfRef.fpga_hf__DOT__sniff__DOT__b_free = ((~ (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute)) 
                                                  & (IData)(vlSelfRef.fpga_hf__DOT__sniff__DOT__b_mute_q));
    vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp = ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_ah) 
                                                 & ((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_start) 
                                                    & ((~ (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_dm)) 
                                                       & (0U 
                                                          == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_rdr)))));
    vlSelfRef.__Vdfg_Regularize_203 = (1U & ((3U == (IData)(vlSelfRef.fpga_hf__DOT____Vcellinp__demod__rate_tag))
                                              ? ((IData)(fpga_hf__DOT__demod__DOT__hp_d) 
                                                 >> 0x0000000dU)
                                              : ((vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum 
                                                  >> 0x00000011U) 
                                                 | (0U 
                                                    == vlSelfRef.fpga_hf__DOT__demod__DOT__hb_sum))));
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
    vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_back 
        = (((IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_clip) 
            & (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__iq_rd_src)) 
           | (IData)(vlSelfRef.fpga_hf__DOT__demod__DOT__rd_fp));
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
    fpga_hf__DOT__demod__DOT__iq_thr_lo = ((~ (0U != 
                                               (0x000001ffU 
                                                & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p 
                                                   >> 8U)))) 
                                           & ((0x000000ffU 
                                               & vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p) 
                                              < ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                                                 << 2U)));
    fpga_hf__DOT__demod__DOT__iq_thr_f = ((IData)(fpga_hf__DOT__demod__DOT__iq_thr_lo)
                                           ? ((IData)(vlSelfRef.fpga_hf__DOT__threshold_high) 
                                              << 2U)
                                           : vlSelfRef.fpga_hf__DOT__demod__DOT__iq_thr_p);
    fpga_hf__DOT__demod__DOT__iq_thr_qt = (fpga_hf__DOT__demod__DOT__iq_thr_f 
                                           < (0x0001ffffU 
                                              & (vlSelfRef.fpga_hf__DOT__demod__DOT__iq_quiet 
                                                 << 1U)));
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
}

bool Vfpga_hf___024root___trigger_anySet__ico(const VlUnpacked<QData/*63:0*/, 2> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__ico(const VlUnpacked<QData/*63:0*/, 2> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(Vfpga_hf___024root___trigger_anySet__ico(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @( ck_1356meg)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @( spck)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @( ncs)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @( adc_d)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 4U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 4 is active: @( mosi)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 5U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 5 is active: @( ssp_dout)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 6U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 6 is active: @( ce)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 7U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 7 is active: @( adc_d10)\n");
    }
    if ((1U & (IData)(triggers[1U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 64 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

bool Vfpga_hf___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vfpga_hf___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vfpga_hf___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge spck)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @(posedge ncs)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 2U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 2 is active: @(posedge ck_1356meg)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 3U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 3 is active: @(negedge ck_1356meg)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vfpga_hf___024root___ctor_var_reset(Vfpga_hf___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vfpga_hf___024root___ctor_var_reset\n"); );
    Vfpga_hf__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelf->ck_1356meg = 0;
    vlSelf->spck = 0;
    vlSelf->ncs = 0;
    vlSelf->adc_d = 0;
    vlSelf->mosi = 0;
    vlSelf->ssp_dout = 0;
    vlSelf->ce = 0;
    vlSelf->adc_d10 = 0;
    vlSelf->ssp_din = 0;
    vlSelf->ssp_frame = 0;
    vlSelf->ssp_clk = 0;
    vlSelf->adc_clk = 0;
    vlSelf->miso = 0;
    vlSelf->pwr_lo = 0;
    vlSelf->pwr_hi = 0;
    vlSelf->pwr_oe1 = 0;
    vlSelf->pwr_oe2 = 0;
    vlSelf->pwr_oe4 = 0;
    vlSelf->dbg = 0;
    vlSelf->fpga_hf__DOT__shift_reg = 0;
    vlSelf->fpga_hf__DOT__adc_half = 0;
    vlSelf->fpga_hf__DOT____Vcellinp__demod__rate_rdr = 0;
    vlSelf->fpga_hf__DOT____Vcellinp__demod__rate_tag = 0;
    vlSelf->fpga_hf__DOT____Vcellinp__flite__enable = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__sync = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__push = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__push_bit = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__fast = 0;
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->fpga_hf__DOT__flite__DOT__ml[__Vi0] = 0;
    }
    vlSelf->fpga_hf__DOT__flite__DOT__add = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__neg = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__a2 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__a4 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__x2 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__x4 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__fit2 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__fit4 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__lock2 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__lock4 = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__d = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__a = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__samp = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__srn = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__whole = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__hit_n = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__hit_i = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__dim = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__big = 0;
    vlSelf->fpga_hf__DOT__flite__DOT__slack = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__rd_a_level = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__rd_a_start = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__hbr = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__hbr_link = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__locked = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__type_b = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__rd_a_prev = 0;
    for (int __Vi0 = 0; __Vi0 < 256; ++__Vi0) {
        vlSelf->fpga_hf__DOT__sniff__DOT__x_ram[__Vi0] = 0;
    }
    vlSelf->fpga_hf__DOT__sniff__DOT__x_abs = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_mute = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_free = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_step = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_cand = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_turn = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_cand = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_turn = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_again = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_over = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__f_new = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_gap = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_active = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_last_x = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_bits = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_sh = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_fall = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_d10 = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_d15 = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_d20 = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_two = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__a_new = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__poll_a = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_state = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_cnt = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_sh = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__poll_b = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_fall = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__card_b = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__word_106 = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__to_arm = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__rt = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__b_was_long = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__u_cnt = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__u_bit = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__u_val = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__soft_a = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__second = 0;
    vlSelf->fpga_hf__DOT__sniff__DOT__lv_sym = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__reader_active = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__reader_level = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__tag_push = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__tag_busy = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_x = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_run = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_rr = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_peak_o = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_clip_o = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_w = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_sniff = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_quiet = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_tick = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_exc = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_above_f = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_above = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_near = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_xp = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_swing = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_sw0 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_sg = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_qwin = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_cx = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_cwin = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_cnear = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_start = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_fp = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_in_sniff = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_wmin = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rdr_ah = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__pre_after_hysteresis = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__reader_falling_edge_time = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__negedge_cnt = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_ph = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_acc_i = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_acc_q = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_blk_i = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_blk_q = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_cur_i = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_cur_q = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_mag = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_peak = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_mag_1 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_deep_1 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_low_q = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_tw = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_dip_end = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rail_gap = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rail_n = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_ans5 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_thr_p = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rl_nxt = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rl_cur = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rl_blk = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_tgt = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_m_nxt = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_m_cur = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_m_blk = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_lo_cur = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_lo_blk = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iqbit = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_sr_mag = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_sr_dip = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rd_cur = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rd_blk = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rd_blk_1 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rd_src = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_rd_back = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_on_ok = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_on_mag = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_on_dip = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__iq_fill = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_n = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_ai = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_aq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_si = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_sq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_lvl = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_lost = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_grp = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_gn = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_go = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_age = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_w = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_on = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_last = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_amp = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_p = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_sum = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_ri = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_rq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_present = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_weak = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_strong = 0;
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->fpga_hf__DOT__demod__DOT__hp_ring[__Vi0] = 0;
    }
    vlSelf->fpga_hf__DOT__demod__DOT__hp_A = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hp_sc = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hp_Tn = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hp_next = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hp_pres = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hp_lo = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_false = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_bi = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_bq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_di = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_dq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_ci = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_cq = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__hb_rdr = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__reader_data = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__tag_data = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_lvl_q = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_lvl_d = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_ev848 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_e = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_e8 = 0;
    vlSelf->fpga_hf__DOT__demod__DOT__rd_dly_t = 0;
    vlSelf->__Vdfg_Regularize_203 = 0;
    vlSelf->__Vdly__fpga_hf__DOT__shift_reg_0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VstlTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__VicoTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__ck_1356meg__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__spck__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__ncs__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__adc_d__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__mosi__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__ssp_dout__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__ce__0 = 0;
    vlSelf->__Vtrigprevexpr___TOP__adc_d10__0 = 0;
    vlSelf->__VicoDidInit = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__spck__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__ncs__1 = 0;
    vlSelf->__Vtrigprevexpr___TOP__ck_1356meg__1 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
}
