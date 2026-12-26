#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void help(void){puts("Usage: phex [OPTION]... [FILE]\nDisplay hexadecimal dump of FILE or standard input.\n  -n LENGTH  interpret only LENGTH bytes\n      --help     display this help and exit\n      --version  output version information and exit");}
int main(int argc,char **argv){unsigned long limit=0,off=0;const char *path=NULL;for(int i=1;i<argc;i++){const char *a=argv[i];if(!strcmp(a,"--help")){help();return 0;}else if(!strcmp(a,"--version")){puts("phex (ProOS coreutils) 0.4.0-gnu");return 0;}else if(!strcmp(a,"-n")&&i+1<argc)limit=strtoul(argv[++i],NULL,0);else path=a;}FILE *fp=path?fopen(path,"rb"):stdin;if(!fp){fprintf(stderr,"phex: cannot open '%s'\n",path);return 1;}unsigned char b[16];size_t r;while((r=fread(b,1,16,fp))>0){if(limit&&off>=limit)break;if(limit&&off+r>limit)r=limit-off;printf("%08lx  ",off);for(size_t j=0;j<16;j++)j<r?printf("%02x ",b[j]):printf("   ");printf(" |");for(size_t j=0;j<r;j++)putchar(isprint(b[j])?b[j]:'.');puts("|");off+=r;}if(path)fclose(fp);return 0;}
