#include <Keypad.h> 

const char num_of_rows = 4;
const char num_of_columns = 3;
//The matrix of the simulation looks different from the matrix of the hardware used in our circuit
//this is because our hardware keypad is a 4*4 matrix while the one we used in the simulation is a 4*3 matrix
char keys[num_of_rows][num_of_columns] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
//pin connections to microprocessor 
char columnPins[num_of_columns] = {2,3,4}; //for pins 1,2 and 3 of the keypad
char rowPins[num_of_rows] = {6,7,8,9};  //for pins A,B,C and D of the keypad

Keypad keypad = Keypad(makeKeymap(keys), rowPins, columnPins, num_of_rows, num_of_columns);

//unassigned initially, the variable holds the values that corresponds to keys pressed on the keypad 
char key;
//pin assignment for 7 Segment Display
int a = 11;
int b = 10;
int c = A2;
int d = A1;
int e = A0;
int f = 12;
int g = 13;

int A,B,C,D,E,F,G;

void setup() {
  
  Serial.begin(9600);

  pinMode(a, OUTPUT);
  pinMode(b, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(d, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(g, OUTPUT);

  A=1; B=1; C=1; D=1; E=1; F=1; G=0;
//since there are analog pins that we connected the 7 segment display to, we included those in this block of digital write function
  digitalWrite(a,A);
  digitalWrite(b,B);
  digitalWrite(c,C);
  digitalWrite(d,D);
  digitalWrite(e,E);
  digitalWrite(f,F);
  digitalWrite(g,G);

}

void loop() {
  // first we get the value of the key based on the key pressed
  key = keypad.getKey();
  if(key){  //if a valid key is pressed
    displayKey(key);  //a function for displaying pressed key based on the matrix predefined
  }

}


void clearDisplay()
{
  digitalWrite(a,LOW);
  digitalWrite(b,LOW);
  digitalWrite(c,LOW);
  digitalWrite(d,LOW);
  digitalWrite(e,LOW);
  digitalWrite(f,LOW);
  digitalWrite(g,LOW);
}

//to display the value of the pressed key on the 7 segment display

  void displayKey(char val)
{
  clearDisplay();

  if(val=='0'){A=HIGH;B=HIGH;C=HIGH;D=HIGH;E=HIGH;F=HIGH;G=LOW;}
  if(val=='1'){A=LOW;B=HIGH;C=HIGH;D=LOW;E=LOW;F=LOW;G=LOW;}
  if(val=='2'){A=HIGH;B=HIGH;C=LOW;D=HIGH;E=HIGH;G=HIGH;}
  if(val=='3'){A=HIGH;B=HIGH;C=HIGH;D=HIGH;E=LOW;F=LOW;G=HIGH;}
  if(val=='4'){A=LOW;B=HIGH;C=HIGH;D=LOW;E=LOW;F=HIGH;G=HIGH;}
  if(val=='5'){A=HIGH;B=LOW;C=HIGH;D=HIGH;E=LOW;F=HIGH;G=HIGH;}
  if(val=='6'){A=HIGH;B=LOW;C=HIGH;D=HIGH;E=HIGH;F=HIGH;G=HIGH;}
  if(val=='7'){A=HIGH;B=HIGH;C=HIGH;D=LOW;E=LOW;F=LOW;G=LOW;}
  if(val=='8'){A=HIGH;B=HIGH;C=HIGH;D=HIGH;E=HIGH;F=HIGH;G=HIGH;}
  if(val=='9'){A=HIGH;B=HIGH;C=HIGH;D=HIGH;E=LOW;F=HIGH;G=HIGH;}
//the lines below will not be displayed even if the corresponding key is pressed, this is because
//the objective of the lab is to display 0-9 when keys are pressed. 
//if one of the values below are pressed, 7 Segment retains the previously displayed number
  if(val=='A'){A=HIGH;B=HIGH;C=HIGH;E=HIGH;F=HIGH;G=HIGH;}
  if(val=='B'){C=HIGH;D=HIGH;E=HIGH;F=HIGH;G=HIGH;}
  if(val=='C'){A=HIGH;D=HIGH;E=HIGH;F=HIGH;}
  if(val=='D'){B=HIGH;C=HIGH;D=HIGH;E=HIGH;G=HIGH;}
  if(val=='E'){A=HIGH;D=HIGH;E=HIGH;F=HIGH;G=HIGH;}
  if(val=='F'){A=HIGH;E=HIGH;F=HIGH;G=HIGH;}

  digitalWrite(a,A);
  digitalWrite(b,B);
  digitalWrite(c,C);
  digitalWrite(d,D);
  digitalWrite(e,E);
  digitalWrite(f,F);
  digitalWrite(g,G);

  Serial.print("Key Pressed: ");
  Serial.println(key);
 }









