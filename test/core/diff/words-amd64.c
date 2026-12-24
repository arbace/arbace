// What this processor does with one amd64 instruction (doc/core/SPEC.md §46.10, bin/lib/core/mach-words): each line of standard input, "HEX FLAGS", is
// run at C + 0x800 in a page of INT3 from one state, and a line is printed: HEX FLAGS SIGNAL RIP, the 16 registers (RAX RCX RDX RBX RSP RBP RSI RDI
// R8 to R15), RFLAGS, MXCSR, the 16 vector registers (low half, high half) and the bytes of the two data pages that changed (L or H, OFFSET=BYTE).
// The state is entered and left in a signal's handler: an INT3 enters it, and the INT3 after the instruction, or its own fault, leaves it. SIGNAL 5
// is a run to the end; RIP is then the INT3's address, the place the instruction went to. The same state is written in words-amd64.ae.
#define _GNU_SOURCE
#include <signal.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <setjmp.h>
#define L 0x10000000ul
#define H 0x110000000ul
#define C 0x50000000ul
static unsigned char *l=(void*)L,*h=(void*)H,*c=(void*)C,sl[8192],sh[8192];
static ucontext_t back; static volatile int state; static long long out[18]; static int sig; static unsigned long fl; static unsigned long long xo[32]; static unsigned mxo;
static unsigned long long in[16]={0x10000200,3,0x5,0x10000210,0x10000240,0x110000220,0x1100001f0,0x110000230,0x100001e0,0xfffffffffffffff0,0x30,0x10000250,0x110000208,0x1122334455667788,0x40,0x10000218};
// ucontext's order: r8..r15 rdi rsi rbp rbx rdx rax rcx rsp rip efl
static const int at[16]={13,14,12,11,15,10,9,8,0,1,2,3,4,5,6,7};
static void on(int s,siginfo_t*i,void*u_){ucontext_t*u=u_;
 if(state==0){ state=1; back=*u; for(int k=0;k<16;k++)u->uc_mcontext.gregs[at[k]]=in[k]; u->uc_mcontext.gregs[16]=out[17]; u->uc_mcontext.gregs[17]=fl; for(int k=0;k<32;k++){unsigned long long v=(k*0x0123456789abcdefull)^(k%3?0x3ff0000000000000ull:0x40490fdb3f800000ull); memcpy((char*)u->uc_mcontext.fpregs->_xmm+8*k,&v,8);} u->uc_mcontext.fpregs->mxcsr=0x1f80; memset(u->uc_mcontext.fpregs->_st,0,128); }
 else { state=2; sig=s; for(int k=0;k<16;k++)out[k]=u->uc_mcontext.gregs[at[k]]; out[16]=u->uc_mcontext.gregs[17]; out[17]=u->uc_mcontext.gregs[16]-(s==SIGTRAP);
  memcpy(xo,u->uc_mcontext.fpregs->_xmm,256); mxo=u->uc_mcontext.fpregs->mxcsr; long long f=u->uc_mcontext.gregs[17]; (void)f; u->uc_mcontext.gregs[17]=back.uc_mcontext.gregs[17]; for(int k=0;k<17;k++)u->uc_mcontext.gregs[k]=back.uc_mcontext.gregs[k]; }}
int main(){ static char alt[65536]; stack_t st={.ss_sp=alt,.ss_size=sizeof alt}; sigaltstack(&st,0);
 struct sigaction a={.sa_sigaction=on,.sa_flags=SA_SIGINFO|SA_ONSTACK|SA_NODEFER}; for(int s=1;s<32;s++) if(s==SIGSEGV||s==SIGILL||s==SIGTRAP||s==SIGBUS||s==SIGFPE||s==SIGALRM) sigaction(s,&a,0);
 mmap(l,8192,7,MAP_FIXED|MAP_PRIVATE|MAP_ANONYMOUS,-1,0); mmap(h,8192,7,MAP_FIXED|MAP_PRIVATE|MAP_ANONYMOUS,-1,0); mmap(c,4096,7,MAP_FIXED|MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 for(int i=0;i<8192;i++){sl[i]=i*7+(i>>8);sh[i]=i*13+5+(i>>8);}
 setvbuf(stdout,0,_IOLBF,0); static char line[256]; while(fgets(line,sizeof line,stdin)){ line[strcspn(line,"\n")]=0; memcpy(l,sl,8192);memcpy(h,sh,8192); alarm(1); memset(c,0xcc,4096); int n=0; char*q=strchr(line,32); fl=strtoul(q+1,0,16); *q=0; for(char*p=line;p[0]&&p[1];p+=2){unsigned b;sscanf(p,"%2x",&b);c[0x800+n++]=b;}
  state=0; out[17]=C+0x800; asm volatile("fninit; int3; fninit; cld":::"memory","cc","xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7","xmm8","xmm9","xmm10","xmm11","xmm12","xmm13","xmm14","xmm15");
  printf("%s %lx %d %llx",line,fl,sig,out[17]); for(int k=0;k<17;k++)printf(" %llx",out[k]); 
  printf(" %x",mxo); for(int k=0;k<32;k++)printf(" %llx",xo[k]); int d=0; for(int i=0;i<8192;i++){ if(l[i]!=sl[i]&&d++<300)printf(" L%x=%02x",i,l[i]);} for(int i=0;i<8192;i++){ if(h[i]!=sh[i]&&d++<300)printf(" H%x=%02x",i,h[i]);} puts("");
 }}
