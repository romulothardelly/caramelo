#include "Tela.h"
#include <Arduino.h>
#include "Botao.h"
#include "ovo_bitmap.h"
#include "animal.h"

Tela tela;

Botao bt1(GPIO_NUM_0);
Botao bt2(GPIO_NUM_2);
Botao bt3(GPIO_NUM_1);

#define LED_R 7
#define LED_G 6
#define LED_B 5

uint32_t tempotela = 0;
uint8_t telaatual = 0;
uint8_t frame = 0;
uint32_t tempoanimacao = 0;


// function declaration
void telaInit();
void tela1();
void tela2();
void tela3();
void showtela();
void showmenu();
void cor(uint8_t r, uint8_t g, uint8_t b);

using Funcao = void (*)();

Funcao telas[] = {
  tela1,
  tela2,
  tela3
};

Animal animal("Maca");


const char* menu1[] = {
  "     0-COMIDA",
  "     1-BRINCAR",
  "     2-DORMIR",
  "       4-LUZ",
  "       3-STATUS",

};

const char* menu2[] = {

  "    0-GOIABA", "     1-BANANA", "     2-PIZZA", "     3-SUSHI"

};

const char* menu3[] = {
  "      0-BOLA", "     1-BONECA", "     2-CASINHA", "     3-CORRER"
};

const char* menu4[] = {
  "      0-CAMA", "     2-REDE"
};

const char* menu5[] = {
   "     0-APAGADO","    1-VERMELHO", "     2-VERDE", "     3-AZUL", "     4-BRANCO", "     5-ROSA", "     6-AMARELO", "     7-LARANJA"
};
const int tamanhoMenus[] = {
  5,
  4,
  4,
  2,
  8
};


const char** menus[] = {
  menu1, menu2, menu3, menu4, menu5
};
uint8_t nivelmenu = 0;
uint8_t subnivelmenu = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  ledcAttach(LED_R, 5000, 8);
  ledcAttach(LED_G, 5000, 8);
  ledcAttach(LED_B, 5000, 8);


  bt1.begin();
  bt2.begin();
  bt3.begin();



  if (!tela.begin()) {
    while (true) {
      delay(100);
    }
  }

  telaInit();
}

void loop() {
  // put your main code here, to run repeatedly:
  uint32_t now = millis();
  /**
  if(now-tempotela>10000){
    if(telaatual==0){
      telaInit();
      telaatual++;
    }else if(telaatual==1){
      tela1();
      telaatual++;
    }else if(telaatual==2){
      tela2();
      telaatual=0;
    }
    tempotela=now;

  }
*/
  /* if(now-tempoanimacao>500){
    tela.drawimage(ovoFrames[frame]);
    frame++;
    if (frame>4){
      frame=0;
    }
    tempoanimacao=now;

  }*/

  if (bt1.clicou()) {
    if (nivelmenu != 0) {
      subnivelmenu = nivelmenu - 1;
      nivelmenu = 0;
    }

    showmenu();



  } else if (bt2.clicou()) {
    if (nivelmenu == 0) {
      nivelmenu = subnivelmenu + 1;  // neste ponto, se estiver no menu principal, salta para os inteis internos
      subnivelmenu = 0;
    }
    if (nivelmenu == 4) {
      if (subnivelmenu == 0) {
        cor(0, 0, 0);//BRANCO
      } else if (subnivelmenu == 1) {
        cor(255, 0, 0);//RED
      } else if (subnivelmenu == 2) {
        cor(0, 255, 0);//GREEN
      } else if (subnivelmenu == 3) {
        cor(0, 0, 255);//BLUE
      } else if (subnivelmenu == 4) {
        cor(255, 255, 255);//WHITE
      } else if (subnivelmenu == 5) {
        cor(255, 20, 80);//PURPLE
      }else if (subnivelmenu == 6) {
        cor(255, 255, 0);//YELLOW
      }else if (subnivelmenu == 7) {
        cor(255, 100, 0);//ORANGE
      }
    }




    showmenu();

  } else if (bt3.clicou()) {  // circula nos subníveis dentro do mesmo menu

    subnivelmenu++;
    if (subnivelmenu >= tamanhoMenus[nivelmenu]) {  //se chegar no final do subnível, volta para o início
      subnivelmenu = 0;
    }
    showmenu();
  }
}

void telaInit() {
  tela.apagar();
  tela.escreverLinha("     Bem vindo", 5, 5);
  tela.escreverLinha("      SISTEMA", 5, 16);
  tela.escreverLinha("        DE", 5, 27);
  tela.escreverLinha("   MONITORAMENTO", 5, 38);
  tela.escreverLinha("    by Thardelly", 5, 49);
  tela.mostrar();
}

void tela1() {
  tela.apagar();
  tela.escreverLinha("       COMIDA       ", 5, 5);
  tela.mostrar();
}

void tela2() {
  tela.apagar();
  tela.escreverLinha("       BRICAR       ", 5, 5);
  tela.mostrar();
}
void tela3() {
  tela.apagar();
  tela.escreverLinha("       DORMIR       ", 5, 5);
  tela.mostrar();
}
void showtela(uint8_t n) {
  tela.apagar();
  tela.escreverLinha(menu1[n], 5, 5);
  tela.mostrar();
}
void showmenu() {
  tela.apagar();
  if (nivelmenu != 5) {
    tela.escreverLinha(menus[nivelmenu][subnivelmenu], 5, 5);
    tela.mostrar();
  } else {
    telastatus();
    tela.mostrar();
  }
}

void telastatus() {
  tela.apagar();

  char linha[20];



  tela.escreverLinha("     Status", 5, 5);
  snprintf(linha, sizeof(linha), "Nome: %s", animal.getname());
  tela.escreverLinha(linha, 5, 16);
  snprintf(linha, sizeof(linha), "Fome: %i", animal.getfood());
  tela.escreverLinha(linha, 5, 27);
  snprintf(linha, sizeof(linha), "Sono: %i", animal.getenergy());
  tela.escreverLinha(linha, 5, 38);
  snprintf(linha, sizeof(linha), "Alegria: %i", animal.gethappiness());
  tela.escreverLinha(linha, 5, 49);
  tela.mostrar();
}
void cor(uint8_t r, uint8_t g, uint8_t b) {
  ledcWrite(LED_R, r);
  ledcWrite(LED_G, g);
  ledcWrite(LED_B, b);
}
