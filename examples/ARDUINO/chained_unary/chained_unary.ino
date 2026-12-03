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
    Serial.print(position - bip_program_start);
  }
  Serial.println();
  error = true;
}

char program[BCC_MAX_PROGRAM_SIZE] =
"// Unary test \n\
print \"Chained unary test:\n\" \n\
@unary = 0 \n\
print \"Expected: 2 - Computed: \", ++++@unary \n\
print \"Expected: 0 - Computed: \", ----@unary \n\
print \"Expected: 1 - Computed: \", --++++@unary \n\
stop\n";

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

  Serial.print("\nBIPLAN machine language:\n\n");
  Serial.print(program);
  uint16_t new_length = strlen(program);
  Serial.println("\n\n--------------------------");
  Serial.print("Compilation duration: ");
  Serial.print(millis() - time);
  Serial.println(" milliseconds");
  Serial.print("BIPLAN program length: ");
  Serial.print(length);
  Serial.println(" bytes");
  Serial.print("BIPLAN compiled program length: ");
  Serial.print(new_length);
  Serial.println(" bytes");
  Serial.print("Reduction: ");
  Serial.print(100 - (new_length * 100.0) / length);
  Serial.println("%");
  Serial.println("Program output:");
  Serial.println();

  bip_init(program, biplan_error_callback, &Serial, &Serial, &Serial);
  if(error) bip_ended = true;
}

void loop() {
  while(bip_run());
  while(true);
}