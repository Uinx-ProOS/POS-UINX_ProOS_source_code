#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static void help(void){puts("Usage: pwhich [OPTION]... COMMAND...\nLocate a command in PATH.\n  -a, --all     print all matching pathnames\n  -s, --silent  no output, return 0 if found\n      --help    display this help and exit\n      --version output version information and exit");}
int main(int argc,char **argv){int all=0,sil=0,nc=0,rc=0;const char *cmds[32];for(int i=1;i<argc;i++){const char *a=argv[i];if(!strcmp(a,"--help")){help();return 0;}else if(!strcmp(a,"--version")){puts("pwhich (ProOS coreutils) 0.4.0-gnu");return 0;}else if(!strcmp(a,"-a")||!strcmp(a,"--all"))all=1;else if(!strcmp(a,"-s")||!strcmp(a,"--silent"))sil=1;else if(nc<32)cmds[nc++]=a;}if(!nc){fprintf(stderr,"pwhich: missing command name\n");return 1;}const char *path=getenv("PATH");if(!path)path="/usr/local/bin:/usr/bin:/bin";for(int i=0;i<nc;i++){int found=0;char *cp=strdup(path);for(char *dir=strtok(cp,":");dir;dir=strtok(NULL,":")){char full[1024];snprintf(full,sizeof(full),"%s/%s",dir,cmds[i]);if(access(full,X_OK)==0){if(!sil)puts(full);found=1;if(!all)break;}}free(cp);if(!found)rc=1;}return rc;}
