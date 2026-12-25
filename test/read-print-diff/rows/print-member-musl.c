#include <signal.h>
#include <sys/stat.h>
static void on(int s) { (void)s; }
int main(void)
{
    struct sigaction sa = { .sa_handler = on };
    struct stat st = { 0 };
    siginfo_t si = { 0 };
    sa.sa_handler = on;
    return (int)st.st_atime + si.si_pid + (sa.sa_handler != on);
}
