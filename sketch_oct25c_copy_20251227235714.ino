#include <Keypad.h>
const byte rows = 4;
const byte cols = 4;
char hexakeys[rows][cols] = {
  {'1','2','3','+'},
  {'4','5','6','-'},
  {'7','8','9','*'},
  {'.','0','=','/'}
};

byte rowpin[rows] = {6, 7, 8, 9};
byte colpin[cols] = {5, 4, 3, 2};
Keypad customKeypad = Keypad(makeKeymap(hexakeys), colpin, rowpin, cols, rows);
int num1 = 0,num2 = 0;
char operation = 0;
bool firstcomplete = false;

void setup(){
  Serial.begin(9600);
  
}

void loop() {
  char k = customKeypad.getKey();
  if (!k) return;
  if (k >= '0' && k <= '9') {
    if (!firstcomplete) {
      num1 = num1 * 10 + (k - '0');
      Serial.print(k);
    }
    else {
      num2 = num2 * 10 + (k - '0');
      Serial.print(k);
      
    }
  }
  

  if (k == '+' || k == '-' || k == '*' || k == '/') {
    operation = k;
    firstcomplete = true;
    Serial.print(' ');
    Serial.print(k);
    Serial.print(' ');
  }
  
  if (k == '=') {
    Serial.print(" = ");
    if (operation == '/' && num2 == 0) {
      Serial.println("error");
      num1 = num2 = 0;
      firstcomplete = false;
      operation = 0;
      return;
    }
    
    int result = 0;
    switch (operation) {
      case '+': 
        result = num1 + num2; 
        break;
      case '-': 
        result = num1 - num2; 
        break;
      case '*': 
        result = num1 * num2; 
        break;
      case '/': 
        result = num1 / num2; 
        break;
      
      
    }
    
    Serial.println(result);
    num1 = num2 = 0;
    operation = 0;
    firstcomplete = false;
  }
  
}