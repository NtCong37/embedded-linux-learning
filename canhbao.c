#include <stdio.h>
#include <unistd.h>

#define LED "/sys/class/leds/user/"
#define NHIET "/sys/class/thermal/thermal_zone0/temp"

int ghi(const char *file, const char *giatri){
    FILE *f = fopen(file, "w");
    if(f == NULL){
      perror(file);
      return -1;
    }
    fprintf(f, "%s", giatri);
    fclose(f);
    return 0;
}

int main(void){
    ghi(LED "trigger", "none");
    while(1){
        int t = 0;
        FILE *f = fopen(NHIET, "r");
 	if(f == NULL){
	   perror(NHIET);
	   return 1;
	}
	fscanf(f, "%d", &t);
	fclose(f);
	printf("Nhiet do: %.1f do C\n", t / 1000.0);
	if(t > 35000) ghi(LED "brightness", "1");
	else ghi(LED "brightness", "0");
	sleep(1);
    }
}
