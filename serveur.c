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
#define END_LINE 0

int main(int argc, char* argv[]){
    int sd, asd;
    unsigned int cliLen;
    pid_t pid;
    struct sockaddr_in cliAddr, servAddr;
    char msg[LONGMAX];
    char* choix[] = {"pierre", "feuille", "ciseau"};
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if(sd<0){
        printf("socket non cree\n");
        return ERROR;
    }
    servAddr.sin_family = AF_INET;
    servAddr.sin_port = htons(SERVEUR_PORT);
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    if(bind(sd, (struct sockaddr *) &servAddr, sizeof(servAddr))<0){
        printf("port occupe\n");
        return ERROR;
    }
    listen(sd, 5);
    while(1){
        printf("En attente de connexion sur le port %d\n", SERVEUR_PORT);
        cliLen = sizeof(cliAddr);
        asd = accept(sd, (struct sockaddr*)&cliAddr, &cliLen);
        if(asd <0){
            printf("connexion non acceptee\n");
            return ERROR;
        }
        printf("connexion recu venant de l'hote <%s>\n", inet_ntoa(cliAddr.sin_addr));
        pid = fork();
        if(pid<0)
            return ERROR;
        if(pid==0){
            srand(time(NULL));
            close(sd);
            int jeu = 0, ack;
            bool play = true;
            while(play==true){
                memset(msg, 0x0, LONGMAX);
                ack = recv(asd, msg, LONGMAX, 0);
                if(ack){
                    int n = atoi(msg);
                    int m = (int) rand()%3;
                    jeu++;
                    memset(msg, 0x0, LONGMAX);
                    if(n == m)
                        sprintf(msg, "jeu[%d]: A : <%s> :: B <%s> : Resultat : Egalite", jeu, choix[n], choix[m]);
                    else{
                        if((n-m==1)|| (n-m == -2))
                            sprintf(msg, "jeu[%d]: A : <%s> :: B <%s> : Resultat : A gagne", jeu, choix[n], choix[m]);
                        else
                            sprintf(msg, "jeu[%d]: A : <%s> :: B <%s> : Resultat : B gagne", jeu, choix[n], choix[m]);
                    }
                    ack = send(asd, msg, strlen(msg)+1, 0);
                    if(ack <0){
                        printf("impossible d'envoyer le message\n");
                        close(asd);
                        return ERROR;
                    }
                    if(jeu == 3){
                        jeu = 0;
                        memset(msg, 0x0, LONGMAX);
                        if(recv(asd, msg, LONGMAX, 0)>0){
                            if(strcmp(msg, "n")==0){
                            play = false;
                            close(asd);
                            return SUCCESS;
                        }
                        }
                    }

                }
            }
        }
        close(asd);
    }
    return SUCCESS;
}