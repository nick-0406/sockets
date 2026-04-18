#include <sys/types.h>
#include <sys/socket.h>
#include<netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <stdbool.h>

#define SUCCESS 0
#define SERVEUR_PORT 2020
#define ERROR -1
#define LONGMAX 100

int main(int argc, char* argv[]){
    int sd, ack, jeu = 0;
    char msg[LONGMAX], valid;
    struct sockaddr_in localAddr, servAddr;
    bool play = true;
    struct hostent *h;

    h = gethostbyname("localhost");
    servAddr.sin_family = h->h_addrtype;
    memcpy((char*) &servAddr.sin_addr.s_addr, h->h_addr_list[0], h->h_length);
    servAddr.sin_port = htons(SERVEUR_PORT);
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if(sd<0){
        printf("socket non cree\n");
        return ERROR;
    }
    localAddr.sin_family = AF_INET;
    localAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    localAddr.sin_port = htons(0);

    if(bind(sd, (struct sockaddr *) &localAddr, sizeof(localAddr))<0){
        printf("port occupe\n");
        close(sd);
        return ERROR;
    }

    if(connect(sd, (struct sockaddr*) &servAddr, sizeof(servAddr))<0){
        printf("impossible d'etablir la connexion\n");
        close(sd);
        return ERROR;
    }
    do{
        int choix;
        do{
        printf("saisir votre choix 0 pour [pierre], 1 pour [feuille] et 2 pour [ciseau] : ");
        scanf(" %d", &choix);
        }while(choix >2 || choix <0);
        memset(msg, 0x0, LONGMAX);
        sprintf(msg, "%d", choix);

        do{
            ack = send(sd, msg, strlen(msg)+1, 0);
        }while(ack<0);
        memset(msg, 0x0, LONGMAX);
        do{
            ack = recv(sd, msg, LONGMAX, 0);
        }while(ack<0);
        printf("\n%s\n", msg);
        if(++jeu == 3){
            jeu = 0;
            do{
                printf("continuer la partie [y/n] ? ");
                scanf(" %c", &valid);
            }while(valid != 'y' && valid != 'n');
            memset(msg, 0x0, LONGMAX);
            sprintf(msg, "%c", valid);    
            do{

                ack = send(sd, msg, strlen(msg)+1, 0);
            }while(ack<0);
            if(valid == 'n')
                play = false;
        }

    } while(play);
    
    close(sd);
    printf("\nAurevoir et merci d'avoir participé\n");
    return SUCCESS;
}