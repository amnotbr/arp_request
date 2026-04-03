#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/if_packet.h>
#include <linux/if_ether.h>
#include <net/ethernet.h>
#include <unistd.h>

#include "include/path.h"




int user_perm()
{
  return getuid();
}


char *get_mac() // ADDRESS IS ALWAYS 12 bytes plus one byte for : so 17 total
{
  FILE *fp;
  char *buffer = (char *)malloc(64);

  fp = fopen(MAC_PATH, "r");
  if (fp == NULL)
  {
    fprintf(stderr, "ERR WITH FP");
    return NULL;
  }


  while (fgets(buffer, 64, fp))
  {
    continue; // don't print anything
  }

  return (char *)buffer;
}



int main(int argc, char **argv)
{
  if (user_perm() > 0)
  {
    fprintf(stderr, "RUN AS ROOT!\n");
    return -1; // default exit err
  }

  int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
  if (sockfd < 0)
  {
    fprintf(stderr, "ERR SOCKFD: %d\n", sockfd);
    return -1;
  }

  char *mac_addr = get_mac();
  struct sockaddr_ll arp_struc;
  arp_struc.sll_addr = AF_PACKET;
  arp_struc.sll_protocol = htons(ETH_P_ARP);


  free(mac_addr);
  close(sockfd);
  return 0;
}
