/************************************************************************************/
/*                                Program Memory                                    */
/************************************************************************************/
byte program_mem [] = {0x74,
                        0x00,
                        0x0A,
                        0x34,
                        0x00,
                        0x01,
                        0x44,
                        0xA2,
                        0x00,
                        0x54,
                        0xA5,
                        0x00,
                        0xFF, // ff เพื่อรีเซตค่าโปรแกรมเคาน์เตอร์เป็น 0 
                        0x00,
                        0x00};   //โปรแกรมเมมมี 8 บิต มี 8 address // ANL A, #A5

/************************************************************************************/
/*                                   data Memory                                    */
/************************************************************************************/

byte data_memory[32]; //จองข้อมูลในdata mem ขนาด 32 บิต

/************************************************************************************/
/*                                8-bit Registers                                   */
/************************************************************************************/

byte Register_X;
byte Register_B;
byte Reg_PC; // program counter Register
byte Register_R0;
/************************************************************************************/
/*                            8-bit State Machine                                   */
/************************************************************************************/

byte state_current;
byte state_next;
byte opcode;
byte operand_high;
byte operand_low;

int count ;
void setup() {
  Serial.begin(9600);
  count=0;
  Serial.println("Setup process");
  delay(1000);
  state_current = 0x00;
  state_next    = 0x00;
  Reg_PC        = 0x00;
}

void loop() { 
  /**************start state machine********************/
  switch(state_current){
    case 0x00 : //fetch
        opcode = program_mem[Reg_PC];
        operand_high = program_mem[Reg_PC+1];
        operand_low = program_mem[Reg_PC+2];
        Serial.println("1) Fetch state");
        Serial.print("opcode       : ");
        Serial.println(opcode,HEX);
        Serial.print("operand_high : ");
        Serial.println(operand_high,HEX);
        Serial.print("operand_low  : ");
        Serial.println(operand_low,HEX);
        Serial.print("Register X : ");
        Serial.println(Register_X,HEX);
        state_next=0x01;
        break;
    case 0x01 : //decode
        Serial.println("2) Decode state");
        switch (opcode){
          case 0x98: // MOV A,#data
            Register_X = operand_low;
            Serial.print("SUB Register X : ");
            Serial.println(Register_X,HEX);
            break;
          case 0x24: // ADD A,#data
            Register_X = Register_X + operand_low;
            Serial.print("ADD Register A : ");
            Serial.println(Register_X,HEX);
            break;
          case 0xFF: // MOV PC,0x00
            Reg_PC = 0x00;
            break;
          case 0x25: // ORL A,#data
            Register_X = Register_X | operand_low;
            Serial.print("ADD Register A : ");
            Serial.println(Register_X,HEX);
            break;   
          case 0xA4: // AND A,#data
            Register_X = Register_X & operand_low;
            Serial.print("MUL Register X : ");
            Serial.println(Register_X,HEX);
            break;  
          case 0xF8: // ORL A,#data
            Register_R0 = Register_X | operand_low;
            Serial.print("ADD Register R0 : ");
            Serial.println(Register_R0,HEX);
            break;   
          default:
            break;
        }
        state_next=0x02;
        break;
    case 0x02 : //Execute
        Serial.println("3) Execute state");
        Reg_PC = Reg_PC + 3;
        if(opcode == 0xFF) Reg_PC = 0x00;
        Serial.print("Register PC : ");
        Serial.println(Reg_PC,HEX);
        state_next=0x00;
        break;
    default:
        Serial.println("Unknow state");
        state_next=0x00;
        break;
  }
  state_current = state_next;
  /**************end state machine********************/
/*
  Serial.print("loop: ");
  Serial.println(count);
  if (count >= 65535){
    count = 0 ;
  }
  else
  {
    count++;
  }
*/
  delay(3000);
}