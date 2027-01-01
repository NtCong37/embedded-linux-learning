#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <linux/input.h>

#define LED "/sys/class/leds/user/"

int ghi(const char* file, const char * giatri){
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
	int fd = open("/dev/input/event5", O_RDONLY);
	if (fd < 0){
		perror("open");
		return 1;
	}
	ghi(LED "trigger", "none");

	struct input_event e;
	int flag = -1;
	while(read(fd, &e, sizeof(e)) == sizeof(e)){
		if(e.type == EV_KEY && e.value == 1){
			if(e.code == KEY_VOLUMEUP){
				flag *= -1;
				if(flag == 1){
					printf("VOL+ : bat den\n");
					ghi(LED "brightness", "1");
				}
				else {
					printf("VOL+ : tat den\n");
					ghi(LED "brightness", "0");
				}
			}
		}
	}
	close(fd);
	return 0;
}
