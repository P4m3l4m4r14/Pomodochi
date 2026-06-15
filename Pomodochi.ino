#include <TFT_eSPI.h>

enum StatePomodoro { OCIOSO, FOCO_1, FOCO_25, FOCO_45, FOCO_60, PAUSA };
StatePomodoro currentState = OCIOSO;

TFT_eSPI tft = TFT_eSPI();
unsigned long previousTime = 0;
const unsigned long sec = 1000; 
int remainingTime = 0;

void setup() {
  tft.init();
  tft.setRotation(0); // Ajusta a rotação (0 a 3) -> será necessário alterar para cada tempo de foco
  
  tft.fillScreen(TFT_BLACK); 

  tft.setCursor(125,30);
  tft.setTextColor(TFT_PINK);
  tft.setTextSize(1); //tamanho 2 é o de melhor visualização, porém ocupa muito espaço da tela, usar ele para palavras pequena
  Serial.begin(9600);
  Serial.print("Iniciando...\n");

  tft.setTextSize(1);
  tft.setTextColor(TFT_PINK, TFT_BLACK); 
  tft.drawCentreString("Tempo Restante", 120, 55, 2);
}

void loop() {
  unsigned long currentTime = millis();

  StatePomodoro foco = lerAcelerometro(); // mudar nome

  if( currentState != foco && currentState != PAUSA){
    initFocus(foco);
  }

  if(currentTime- previousTime >= sec){
    previousTime = currentTime;

    if(currentState != OCIOSO && remainingTime > 0){
      remainingTime--;
      printTime();
    }else if(currentState != OCIOSO && remainingTime == 0){
      finishCicle();
    }
  }
  
}

void initFocus(StatePomodoro state){
  currentState = state;
  int time = 1;

  // switch case
  if(state == FOCO_25) time = 25;
  if(state == FOCO_45) time = 45;
  if(state == FOCO_60) time = 60;

  remainingTime = time * 60;
  textoDestaque("Foco de " + String(time)+ " min!", TFT_PINK);
}

void finishCicle(){
  if(currentState == FOCO_1 || currentState == FOCO_25 || currentState == FOCO_45 || currentState == FOCO_60 ){

    currentState = PAUSA;
    remainingTime = 5*60;
   
    textoDestaque("PAUSA", TFT_SKYBLUE);
    
  }else if(currentState == PAUSA){
    textoDestaque("PAUSA CONCLUIDA!", TFT_PINK);
    Serial.println("PAUSA CONCLUÍDA!\n");
    currentState = OCIOSO;
  }

}

void printTime(){
  int min = remainingTime/60;
  int seconds = remainingTime%60;
  
  tft.setTextColor(TFT_PINK, TFT_BLACK);
  tft.setCursor(75,25);
  tft.setTextSize(3);
  tft.printf("%02d:%02d", min, seconds);
  Serial.printf("Tempo Restante: %02d:%02d\n", min, seconds);
}

void textoDestaque(String text, int color){ 
  tft.setTextPadding(240);

  tft.setTextSize(1);
  tft.setTextColor(color, TFT_BLACK);
  tft.drawCentreString(text, 120, 200, 2);

  tft.setTextPadding(0);
}

StatePomodoro lerAcelerometro(){
  // essa função vai ler o valor do acelerômetro e identificar qual a posição que ele ta e retornar o estado q aquele valo representa, 
  //com isso vai mudar orientação ta tela tbm
  return FOCO_1;
}
