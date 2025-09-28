/* hello_signal.c */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t handler_called = 0;
void handler(int signum)
{ //signal handler
  printf("Hello World!\n");
  handler_called = 1;
  //rescheduling the alarm
  alarm(5);
  //exit(1); //exit after printing
}

int main(int argc, char * argv[])
{
  signal(SIGALRM,handler); //register handler to handle SIGALRM
  
  alarm(5); //Schedule a SIGALRM for 5 seconds
  //busy wait for signal to be delivered{
  while(1) {
    if(handler_called){
      printf("Turning was right!\n");
      handler_called = 0;
    }
  }
  return 0; //never reached
}