#include <stdio.h>
#include <unistd.h>

#define LED "/sys/class/leds/user/"

int ghi(const char *file, const char *giatri){
    FILE *f =fopen(file, "w");
    if(f == NULL){
       perror(file);
       return -1;
    }
    fprintf(f, "%s", giatri);
    fclose(f);
    return 0;
}

int main(void){
    if(ghi(LED "trigger", "none") < 0) return 1;
    for(int i = 0; i < 10; i++){
       ghi(LED "brightness", "1");
       usleep(300000);
       ghi(LED "brightness", "0");
       usleep(300000);
    }
    return 0;
}
