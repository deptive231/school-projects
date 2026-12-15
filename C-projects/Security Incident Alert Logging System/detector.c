#include "alert.h"

/* Sample alerts are intentionally mixed by priority. */
static const AlertMessage alerts[ALERT_COUNT] = {
    {1, "Repeated failed login attempts", AUTH_SERVER, LOW, AUDIT},
    {2, "SQL injection attempt", DATABASE_SERVER, HIGH, BLOCK},
    {3, "Unusual outgoing traffic", WEB_SERVER, MEDIUM, REPORT},
    {4, "Suspicious payment request", PAYMENT_GATEWAY, HIGH, ISOLATE},
    {5, "Unrecognized email attachment", EMAIL_SERVER, LOW, REPORT},
    {6, "Abnormal database query volume", DATABASE_SERVER, MEDIUM, AUDIT},
    {7, "Credential stuffing detected", AUTH_SERVER, HIGH, BLOCK},
    {8, "Unexpected web service restart", WEB_SERVER, LOW, AUDIT},
    {9, "Potential payment fraud", PAYMENT_GATEWAY, MEDIUM, REPORT},
    {10, "Malicious email link", EMAIL_SERVER, HIGH, BLOCK},
    {11, "Unusual administrator login", AUTH_SERVER, MEDIUM, ISOLATE},
    {12, "Web server configuration change", WEB_SERVER, LOW, AUDIT}
};

int send_alert(mqd_t mq, const AlertMessage *alert){
        if(mq_send(mq,(const char *)alert, sizeof(*alert), alert->priority)==-1)return -1;
    return 0;
}

int main(void){
    struct mq_attr attr = {0};
    attr.mq_maxmsg = 10;
    attr.mq_msgsize=sizeof(AlertMessage);

    mqd_t mq = mq_open(QUEUE_NAME, O_CREAT | O_WRONLY, 0600, &attr);
    if (mq==(mqd_t)-1){
        perror("mq_open");
        exit(EXIT_FAILURE);
    }

    for(int i=0; i<ALERT_COUNT;i++){
        if(send_alert(mq,&alerts[i])==-1){
            perror("mq_send");
            if(mq_close(mq)==-1){
                perror("mq_close");
                exit(EXIT_FAILURE);
            }
            exit(EXIT_FAILURE);
        }
    }

    AlertMessage terminateAlert={0};
    terminateAlert.message_id=TERMINATION_ID;
    terminateAlert.priority=0;

    if(send_alert(mq,&terminateAlert)==-1){
        perror("mq_send");
        if(mq_close(mq)==-1){
            perror("mq_close");
            exit(EXIT_FAILURE);
        }
        exit(EXIT_FAILURE);
    }
  
    if(mq_close(mq)==-1){
        perror("close message queue");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}
