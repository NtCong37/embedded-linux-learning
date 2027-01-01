#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <net/if.h>
#include <sys/socket.h>
#include <linux/can.h>
#include <linux/can/raw.h>

int main(void){
	int s = socket(PF_CAN, SOCK_RAW, CAN_RAW);
	if(s < 0){
		perror("socket");
		return 1;
	}
	struct sockaddr_can addr;
	memset(&addr, 0, sizeof(addr));
	addr.can_family = AF_CAN;
	addr.can_ifindex = if_nametoindex("can0");
	if(bind(s, (struct sockaddr *)&addr, sizeof(addr)) < 0){
		perror("bind");
		return 1;
	}
	while(1){
		struct can_frame k;
		if(read(s, &k, sizeof(k)) != sizeof(k)){
			perror("read");
			break;
		}
		if(k.can_id == 0x123 && k.can_dlc >= 2){
			int adc = (k.data[0] << 8) | k.data[1];
			printf("ADC = %d -> %d%%\n", adc, adc * 100 / 4095);
		}
	}
	close(s);
	return 0;
}
