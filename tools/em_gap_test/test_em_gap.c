// Host test of em_gap.c. Build: see /tmp/gaptest. Not run on a Proxmark.
#include <stdio.h>
#include <stdint.h>
#include "em_gap.h"  // armsrc, via -I
static int fails=0;
static void eq(const char*n,uint32_t got,uint32_t want){ if(got!=want){printf("FAIL %s: got %u want %u\n",n,got,want);fails++;} }
int main(void){
    // a millisecond or less: the standard slot, whatever the last bit
    eq("0",            em_gap_to_fdt_n(0),            EM_GAP_FDT_N_BASE);
    eq("1172",         em_gap_to_fdt_n(1172),         EM_GAP_FDT_N_BASE);
    eq("exactly 1ms",  em_gap_to_fdt_n(EM_GAP_ONE_MS_FC), EM_GAP_FDT_N_BASE);
    // just over a millisecond: a slot above the base
    uint16_t over = em_gap_to_fdt_n(EM_GAP_ONE_MS_FC+1);
    if(over<=EM_GAP_FDT_N_BASE){printf("FAIL over: %u\n",over);fails++;}
    // a 2 ms gap: base + round((27120-784)/128)
    eq("2ms", em_gap_to_fdt_n(2*EM_GAP_ONE_MS_FC), EM_GAP_FDT_N_BASE + (2*EM_GAP_ONE_MS_FC-EM_GAP_BASE_FC+EM_GAP_STEP_FC/2)/EM_GAP_STEP_FC);
    // the answer slot really lands near the gap (within one step)
    for(uint32_t ms=2; ms<=50; ms++){
        uint32_t gap=ms*EM_GAP_ONE_MS_FC;
        uint32_t n=em_gap_to_fdt_n(gap);
        uint32_t back=EM_GAP_BASE_FC + (n-EM_GAP_FDT_N_BASE)*EM_GAP_STEP_FC;
        long d=(long)back-(long)gap;
        if(d<-(long)EM_GAP_STEP_FC||d>(long)EM_GAP_STEP_FC){printf("FAIL roundtrip %ums d=%ld\n",ms,d);fails++;}
    }
    // a huge gap clamps and never overflows the slot
    eq("clamp", em_gap_to_fdt_n(0xFFFFFFFFu), EM_GAP_FDT_N_MAX);

    // type B: a millisecond or less keeps the simulator's own TR0 (0)
    eq("b 0",   em_gap_b_ticks(0),                 0);
    eq("b 1ms", em_gap_b_ticks(EM_GAP_ONE_MS_FC),  0);
    // just over a millisecond: a real wait, in ticks of 32 carrier periods
    uint32_t b2 = em_gap_b_ticks(2*EM_GAP_ONE_MS_FC);
    eq("b 2ms", b2, (2*EM_GAP_ONE_MS_FC)/EM_GAP_B_FC_PER_TICK);
    // the wait really lands near the gap (within one tick)
    for(uint32_t ms=2; ms<=300; ms++){
        uint32_t gap=ms*EM_GAP_ONE_MS_FC;
        uint32_t back=em_gap_b_ticks(gap)*EM_GAP_B_FC_PER_TICK;
        long d=(long)back-(long)gap;
        if(d<-(long)EM_GAP_B_FC_PER_TICK||d>0){printf("FAIL b roundtrip %ums d=%ld\n",ms,d);fails++;}
    }
    if(!fails) printf("OK em_gap: all checks passed\n");
    return fails?1:0;
}
