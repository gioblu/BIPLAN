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
};

char program[] =
"// Test inc speed \n\
print \"BIPLAN cycles test start...\n\" \n\
@inc = 0 \n\
@time = millis \n\
for #i = 0 to 10000 \n\
 ++@inc \n\
next \n\
print millis - @time, \"ms - for   10000 increments\", \"\n\" \n\
@inc = 0\n\
@time = millis\n\
while @inc < 10000 \n\
  ++@inc \n\
next \n\
print millis - @time, \"ms - while 10000 increments\", \"\n\" \n\
print \"BIPLAN cycles test ended.\n\" \n\
stop\n";

void setup() {
  pinMode(13, OUTPUT);
  Serial.begin(115200);
  // Show human readable input program
  Serial.print("\nBIPLAN human-readable source:\n\n");
  Serial.print(program);
  uint16_t length = strlen(program);
  // Print stats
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

  // Print compiled source
  Serial.print("\nBIPLAN machine language:\n\n");
  Serial.print(program);
  uint16_t new_length = strlen(program);
  // Print Stats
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
  // Initialize interpreter
  bip_init(
    program,
    biplan_error_callback,
    &Serial,
    &Serial,
    &Serial
  );
  // Check for compilation errors
  if(error) {
    bip_ended = true;
    Serial.println("Fix your code and retry.");
  }
}

void loop() {
  while(bip_run());
  while(true);
}
