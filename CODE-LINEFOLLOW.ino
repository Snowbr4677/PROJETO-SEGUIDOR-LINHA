Codigo final do seguidor de linhas
#define M1 9
#define M2 11
#define dir1 8
#define dir2 10

#define pin_S1 7
#define pin_S2 6

bool Sensor1 = 0;
bool Sensor2 = 0;

int velocidade = 120;

char ultimaDirecao = 'R'; // 'R' = reto, 'E' = esquerda, 'D' = direita

void setup(){
  pinMode(M1, OUTPUT);
  pinMode(M2, OUTPUT);
  pinMode(dir1, OUTPUT);
  pinMode(dir2, OUTPUT);

  digitalWrite(dir1, LOW);
  digitalWrite(dir2, LOW);

  pinMode(pin_S1, INPUT);
  pinMode(pin_S2, INPUT);
}

void loop(){
  Sensor1 = digitalRead(pin_S1);
  Sensor2 = digitalRead(pin_S2);

  if((Sensor1 == 1) && (Sensor2 == 0)){ // Linha à esquerda
    analogWrite(M1, 0);
    analogWrite(M2, velocidade);
    ultimaDirecao = 'E';
  }
  else if((Sensor1 == 0) && (Sensor2 == 1)){ // Linha à direita
    analogWrite(M1, velocidade);
    analogWrite(M2, 0);
    ultimaDirecao = 'D';
  }
  else if((Sensor1 == 0) && (Sensor2 == 0)){ // Reto: ambos sensores na linha preta
    analogWrite(M1, velocidade);
    analogWrite(M2, velocidade);
    ultimaDirecao = 'R';
  }
  else if((Sensor1 == 1) && (Sensor2 == 1)){ // Perdeu a linha (ambos sensores no branco)
    // Só faz busca girando se estava em curva
    if(ultimaDirecao == 'E'){
      analogWrite(M1, 0);
      analogWrite(M2, velocidade);
    }
    else if(ultimaDirecao == 'D'){
      analogWrite(M1, velocidade);
      analogWrite(M2, 0);
    }
    else {
      // Se estava reto e perdeu linha, para os motores (evita ir e vir na reta)
      analogWrite(M1, 0);
      analogWrite(M2, 0);
    }
  }
}