/*
 * lab1 初始骨架代码(自动生成): 系统启动与串口控制台输出。
 * 启动至此的前期初始化流程，需要由你在本实验中设计并实现。
 * 你需要实现: entry.S(start 前的 M 态准备可另置 start.c)、串口轮询输出、
 * 最小 printf。链接脚本 kernel.ld 带注释保留; 底层宏 riscv.h 完整保留。
 * 代码导读路线与设计引导问题详见《实验说明书(lab1)》。
 *
 * 两个环境注意事项(说明书 §2"环境前置条件"与附录 C, 动手前必读):
 *  1. start() 的 M→S 切换清单必须包含 PMP 配置(最简两行):
 *       w_pmpaddr0(0x3fffffffffffffull); w_pmpcfg0(0xf);
 *     否则在新版 QEMU 上 mret 进 S 态的第一条取指即触发 fault(全程无输出)。
 *  2. entry.S 里的陷阱向量标号前加 .balign 4(mtvec 要求 4 字节对齐,
 *     不满足时写入会被硬件静默丢弃)。
 */

#include "course_sid.h"
#include "types.h"
#include "riscv.h"

void main();

__attribute__((aligned(16))) char stack0[1024 * LAB1_STACK_KB]; //12KB的栈

void start() {
    //设置MPP位为S态,mret后CPU状态变为S态
    unsigned long x = r_mstatus();
    x &= ~MSTATUS_MPP_MASK;
    x |= MSTATUS_MPP_S;
    w_mstatus(x);

    //设置mepc为main函数地址,mret跳入main()执行
    w_mepc((uint64) main);

    //配置PMP寄存器
    w_pmpaddr0(0x3fffffffffffffull); //地址空间 2^54
    w_pmpcfg0(0xf); //pmpcfg0最低三位分别对应执行,读,写权限

    //设置stap为零,禁止分页
    w_satp(0);

    //执行mret指令 进入main()
    asm volatile("mret");
}