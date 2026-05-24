#include <stdio.h>
#include <unistd.h>
#include <sys/utsname.h>
#include <pwd.h>
#include <string.h>
#include <pt/types.h> 

#define TUX_WIDTH 18 
#define VERSION "1.0"

void
get_cpu(cpub, size)
		u8 *cpub;
		size_t size;
{
    FILE *f = fopen("/proc/cpuinfo", "r");
    if (!f) 
    { 
        snprintf(cpub, size, "CPU: N/A"); 
        return;
    }
    
    u8 line[512];
    while (fgets(line, sizeof(line), f)) 
    {
        if (strncmp(line, "model name", 10) == 0) 
        {
            u8 *p = strchr(line, ':');
            if (p) 
            {
                p++; 
                while (*p == ' ' || *p == '\t') p++;
                
                u8 *newline = strchr(p, '\n');
                if (newline) *newline = '\0';
                
                snprintf(cpub, size, "CPU: %s", p);
                fclose(f);
                return;
            }
        }
    }
    fclose(f);
    snprintf(cpub, size, "CPU: N/A");
}

void 
get_gpu(gpub, size)
		u8 *gpub;
		size_t size; 
{
    FILE *f;
    u8 line[512];
    
    
    f = fopen("/proc/driver/nvidia/version", "r");
    if (f) 
    {
        if (fgets(line, sizeof(line), f)) 
        {
            line[strcspn(line, "\n")] = 0;
            snprintf(gpub, size, "GPU: NVIDIA %s", line);
            fclose(f);
            return;
        }
        fclose(f);
    }
    
    f = popen("lspci | grep -i 'vga\\|3d\\|display' | head -n1 | sed 's/.*\\[AMD\\/ATI\\]/AMD\\/ATI/;s/ (rev.*
    if (f)
    {
        if (fgets(line, sizeof(line), f))
        {
            line[strcspn(line, "\n")] = 0;

            u8 *p = line;
            while (*p == ' ' || *p == '\t') p++;
            
            if (*p != '\0')
            {
                snprintf(gpub, size, "GPU: %s", p);
                pclose(f);
                return;
            }
        }
        pclose(f);
    }
    
    snprintf(gpub, size, "GPU: N/A");
}

void 
get_mem(memb, size) 
		u8 *memb;
		size_t size;
{
    FILE *f = fopen("/proc/meminfo", "r");
    if (!f) 
	{
		snprintf(memb, size, "Mem: N/A");
	   	return; 
	}

    u64 mem_total = 0, mem_free = 0, buffers = 0, cached = 0; 
    u8 line[256];

    while (fgets(line, sizeof(line), f)) 
	{
        sscanf(line, "MemTotal: %lu kB", &mem_total);
        sscanf(line, "MemFree: %lu kB", &mem_free);
        sscanf(line, "Buffers: %lu kB", &buffers);
        sscanf(line, "Cached: %lu kB", &cached);
    }
    fclose(f);

    u64 used = mem_total - mem_free - buffers - cached;
    snprintf(memb, size, "Mem: %lu MB / %lu MB", used / 1024, mem_total / 1024);
}

void
get_kernel(kernelb, size) 
		u8 *kernelb;
		size_t size;
{
    struct utsname u;
    if (uname(&u) == 0)
    {
        snprintf(kernelb, size, "Kernel: %s", u.release);
    }
    else
    {
        snprintf(kernelb, size, "Kernel: N/A");
    }
}

void 
print_reifetch(void) 
{
    const u8 *tux[] = {
        "   .--.",
        "  |o_o |",
        "  |:_/ |",
        " 
        "(|     | )",
        "/'\\_   _/`\\",
        "\\___)=(___/"
    };
    u32 tux_lines = 7;
    
    u8 host[256];
    struct passwd *pw = getpwuid(getuid());
    gethostname(host, sizeof(host));
    
    u8 prompt[512];
    snprintf(prompt, sizeof(prompt), "%s@%s", pw ? pw->pw_name : "unknown", host);
    
    u8 kernel[128], cpu[256], mem[128], gpu[256];
    get_kernel(kernel, sizeof(kernel));
    get_gpu(gpu, sizeof(gpu));
    get_cpu(cpu, sizeof(cpu));
    get_mem(mem, sizeof(mem));
    
    const u8 *info[] = {prompt, "----------------", kernel, gpu, cpu, mem};
    u32 info_lines = sizeof(info) / sizeof(info[0]);
    
    u32 max_lines = tux_lines > info_lines ? tux_lines : info_lines;
    
    for (u32 i = 0; i < max_lines; i++) 
    {
        if (i < tux_lines)
        {
            printf("%-*s", TUX_WIDTH, tux[i]);
        }
        else
        {
            printf("%-*s", TUX_WIDTH, ""); 
        }
        
        if (i < info_lines)
        {   
            printf("  %s", info[i]);
        }
        printf("\n");
    }
}

u32
main(argc, argv, envp) 
	u32 argc;
	u8 *argv[];
	u8 **envp;
{
    print_reifetch();
    return (0);
}
