/* BIPLAN conditions test - Arduino Mega.
   Include the implementation files directly (single translation unit). */
#include "BIPLAN.c"
#include "BCC.c"

bool error = false;
bcc_error_t bcc_error_callback = NULL;   /* extern in BCC.h — define it here */

void bcc_error_handler(uint16_t line, const char *position, const char *string) {
  Serial.print("Compilation error: ");
  Serial.print(string);
  Serial.print(" (line ");
  Serial.print(line);
  Serial.println(")");
  error = true;
}

void biplan_error_callback(const char *position, const char *string) {
  Serial.print("Runtime error: ");
  Serial.print(string);
  if(position) {
    Serial.print(" ");
    Serial.print(*position);
    Serial.print(" at position ");
    Serial.println(position - bip_program_start);
  } else Serial.println();
  error = true;
}

char program[BCC_MAX_PROGRAM_SIZE] =
"// Condition test \n\
print \"BIPLAN conditions test start...\n\" \n\
block(false) \n\
stop\n\
function block($condition) \n\
  if $condition  \n\
    print \"Block if fail\n\" \n\
  end \n\
  if not $condition \n\
    print \"Block if ok\n\" \n\
  end \n\
return 0\n\
done\n";

void setup() {
  pinMode(13, OUTPUT);
  Serial.begin(115200);

  Serial.print("\nBIPLAN human-readable source:\n\n");
  Serial.print(program);
  uint16_t length = strlen(program);
  Serial.println("\n--------------------------");
  Serial.print("Program length: ");
  Serial.print(length);
  Serial.println(" bytes\n");

  uint32_t time = millis();
  bcc_error_callback = bcc_error_handler;
  if(!bcc_run(program)) {
    Serial.println("Compilation failed. Fix your code and retry.");
    error = true;
  }
  uint16_t new_length = strlen(program);

  Serial.print("\nBIPLAN machine language:\n\n");
  Serial.print(program);
  Serial.println("\n\n--------------------------");
  Serial.print("Compilation duration: ");
  Serial.print(millis() - time);
  Serial.println(" milliseconds");
  Serial.print("Reduction: ");
  Serial.print(100 - (new_length * 100.0) / length);
  Serial.println("%");
  Serial.println("Program output:\n");

  bip_init(program, biplan_error_callback, &Serial, &Serial, &Serial);
  if(error) bip_ended = true;
}

void loop() {
  while(bip_run());
  while(true);
}