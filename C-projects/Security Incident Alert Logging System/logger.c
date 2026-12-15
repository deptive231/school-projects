#include "alert.h"

int receive_alert(mqd_t mq, AlertMessage *alert){
    if (mq_receive(mq, (char*)alert, sizeof(*alert),NULL)==-1) return -1;
    return 0;
}

int log_alert(int fd, const AlertMessage *alert){
    ssize_t total_written=0;
    ssize_t bytes_written=0;
    while(total_written<(ssize_t)sizeof(*alert)){
        bytes_written = write(fd,(const char *)alert+total_written,sizeof(*alert)-total_written);

        if(bytes_written==-1)return -1;

        total_written+=bytes_written;
    }
    return 0;
}

void cleanup(mqd_t mq,int fd){
    if(close(fd)){
        perror("close");
        exit(EXIT_FAILURE);
    }
    if(mq_close(mq)==-1){
            perror("mq_close");
            exit(EXIT_FAILURE);
    }
    if(mq_unlink(QUEUE_NAME)){
        perror("mq_unlink");
        exit(EXIT_FAILURE);
    } 
}

int main(void){
       mqd_t mq = mq_open(QUEUE_NAME,O_RDONLY);
        if (mq==(mqd_t)-1){
        perror("mq_open");
        exit(EXIT_FAILURE);
        }

       int fd=open("alerts.bin", O_WRONLY | O_CREAT | O_TRUNC, 0644);
       if(fd<0){
        perror("open_failed");
        exit(EXIT_FAILURE);
       } 

       AlertMessage receivedAlert;
       int returned=0;

       while((returned=receive_alert(mq,&receivedAlert))==0){
            if(receivedAlert.message_id==TERMINATION_ID)break;
            else if(log_alert(fd,&receivedAlert)==-1){
                perror("log_alert");
                cleanup(mq,fd);
                break;
           }
        }
        // if returned failed
        if(returned==-1){
            perror("mq_receive");
            cleanup(mq,fd);
            exit(EXIT_FAILURE);
        }
        cleanup(mq,fd);
    return EXIT_SUCCESS;
}
