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

 #include "stdarg.h"
void consputc(const char c);
char *long_to_str(long n,char *buf){
    char tmp[32];
    int i = 0;
    int neg = 0;
    unsigned long u = (unsigned long)n;
    if(n<0){
        neg = 1;
        u = -u;
    }

    if(u == 0){
        tmp[i++] = '0';
    }else if(u > 0){
        while(u > 0){
            tmp[i++] = '0' + (u%10);
            u /= 10;
        }
    }
    if(neg){
        tmp[i++] = '-';
    }
    int j = 0;
    while((--i)>=0){
        buf[j++] = tmp[i];
    }
    buf[j] = '\0';
    return buf;
 }
 char *x_to_str(unsigned int n,char *buf){
    char tmp[8];
    unsigned int u = 0;
    int i = 0;
    while(n>0){
        u = n % 16;
        if(u > 9){
            tmp[i++] = 'a' + (u - 10);
        }else{
            tmp[i++] = '0' + u;
        }
        n /= 16;
    }
    int j = 2;
    buf[0] = '0';
    buf[1] = 'x';
    while ((--i) >= 0)
    {
        buf[j++] = tmp[i];
    }
    buf[j] = '\0';
    return buf;
 }
 void printf(const char *fmt, ...)
 {
    va_list ap;
    va_start(ap, fmt);
    const char* s;
    for(const char *p = fmt; *p; p++){
        if(*p == '%'){
            p++;
            switch (*p)
            {
            case 'd':
                char long_buf[32];
                s = long_to_str(va_arg(ap,long),long_buf);
                for(;*s;s++){
                    consputc(*s);
                }
                break;
            case 's':
                s = va_arg(ap,char *);
                for(;*s;s++){
                    consputc(*s);
                }
                break;
            case 'x':
                char x_buf[8];
                s = x_to_str(va_arg(ap,unsigned int),x_buf);
                for(;*s;s++){
                    consputc(*s);
                }
                break;
            case '%':
                consputc('%');
                break;
            
            default:
                consputc('e');
                consputc('r');
                consputc('r');
                consputc('o');
                consputc('r');
                break;
            }
        }else {
            consputc(*p);
        }

    }
 }

 