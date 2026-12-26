#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void help(void){puts("Usage: pstrings [OPTION]... [FILE]...\nDisplay printable strings in binary files.\n  -n NUMBER  locate sequences at least NUMBER characters long (default 4)\n      --help     display this help and exit\n      --version  output version information and exit");}
static void scan(FILE *fp,int minlen){char buf[4096];int n=0,c;while((c=fgetc(fp))!=EOF){if(isprint(c)||c=='\t'){if(n<4095)buf[n++]=(char)c;}else{if(n>=minlen){buf[n]='\0';puts(buf);}n=0;}}if(n>=minlen){buf[n]='\0';puts(buf);}}
int main(int argc,char **argv){int minlen=4,nf=0,rc=0;const char *fs[32];for(int i=1;i<argc;i++){const char *a=argv[i];if(!strcmp(a,"--help")){help();return 0;}else if(!strcmp(a,"--version")){puts("GNU strings compatible pstrings (ProOS pbin) 0.4.0-gnu");return 0;}else if(!strcmp(a,"-n")&&i+1<argc)minlen=atoi(argv[++i]);else if(nf<32)fs[nf++]=a;}if(minlen<1)minlen=4;if(!nf){scan(stdin,minlen);return 0;}for(int i=0;i<nf;i++){FILE *fp=fopen(fs[i],"rb");if(!fp){fprintf(stderr,"pstrings: '%s': No such file\n",fs[i]);rc=1;continue;}scan(fp,minlen);fclose(fp);}return rc;}
