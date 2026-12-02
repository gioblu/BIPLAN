#pragma once

#if defined(ARDUINO)
  #include "Arduino.h"
  #include "BIPLAN_Bounds.h"

  /* String conversion (ported verbatim from LINUX, pure C) --------------- */
  
  inline void fast_ltoa(unsigned long value, char* string, uint16_t shift) {
    unsigned char index = BP_NUM_MAX;
    char buffer[BP_NUM_MAX];
    string = string + shift;
    do { buffer[--index] = '0' + (value % 10); } while (value /= 10);
    do { *string++ = buffer[index]; } while(++index < BP_NUM_MAX);
    *string = 0;
  };
  
  inline long fast_atol(const char *p) {
    int c = *(p++), x = 0;
    for(; c > 47 && c < 58; c = *(p++)) x = (x << 1) + (x << 3) + c - 48;
    return x;
  };

  #ifndef BPM_LTOA
    #define BPM_LTOA(L, A, S) fast_ltoa(L, A, S)
  #endif
  #ifndef BPM_ATOL
    #define BPM_ATOL fast_atol
  #endif
  #ifndef BPM_ATOF
    #define BPM_ATOF atof
  #endif

  /* Arduino IO (real hardware) ------------------------------------------- */
  #ifndef BPM_AREF
    #define BPM_AREF analogReference
  #endif
  #ifndef BPM_AREAD
    #define BPM_AREAD analogRead
  #endif
  #ifndef BPM_IO_WRITE
    #define BPM_IO_WRITE digitalWrite
  #endif
  #ifndef BPM_IO_READ
    #define BPM_IO_READ digitalRead
  #endif
  #ifndef BPM_IO_MODE
    #define BPM_IO_MODE pinMode
  #endif
  #ifndef BPM_IO_PULL_DOWN
    #define BPM_IO_PULL_DOWN(P) ((void)0)
  #endif

  /* Random --------------------------------------------------------------- */
  #ifndef BPM_RANDOM
    #define BPM_RANDOM random
  #endif
  #ifndef BPM_RANDOM_SEED
    #define BPM_RANDOM_SEED randomSeed
  #endif

  /* Print — ONE argument, writes to the Stream passed to bip_init --------- */
  #ifndef BPM_PRINT_T
    #define BPM_PRINT_T Stream *
  #endif
  #ifndef BPM_PRINT_WRITE
    #define BPM_PRINT_WRITE(C) bip_print_fun->print(C)
  #endif
  #ifndef BPM_PRINT_FLUSH
    #define BPM_PRINT_FLUSH(S) S->flush()
  #endif
  #ifndef BPM_PRINT_CLEAR
    #define BPM_PRINT_CLEAR ((void)0)            /* stub */
  #endif
  #ifndef BPM_PRINT_CURSOR
    #define BPM_PRINT_CURSOR(X, Y) ((void)0)     /* stub */
  #endif

  /* Serial --------------------------------------------------------------- */
  #ifndef BPM_SERIAL_T
    #define BPM_SERIAL_T Stream *
  #endif
  #ifndef BPM_SERIAL_OPEN
    #define BPM_SERIAL_OPEN(S, N, B) ((void)0)   /* stub: call Serial.begin() in your sketch */
  #endif
  #ifndef BPM_SERIAL_AVAILABLE
    #define BPM_SERIAL_AVAILABLE(S) S->available()
  #endif
  #ifndef BPM_SERIAL_READ
    #define BPM_SERIAL_READ(S) S->read()
  #endif
  #ifndef BPM_SERIAL_WRITE
    #define BPM_SERIAL_WRITE(S, D) S->write(D)
  #endif
  #ifndef BPM_SERIAL_FLUSH
    #define BPM_SERIAL_FLUSH(S) S->flush()
  #endif

  /* User input ----------------------------------------------------------- */
  #ifndef BPM_INPUT_T
    #define BPM_INPUT_T Stream *
  #endif
  #ifndef BPM_INPUT
    #define BPM_INPUT(S) S->read()
  #endif
  #ifndef BPM_INPUT_GET
    #define BPM_INPUT_GET(S) S->read()
  #endif

  /* Files — unimplemented stubs ------------------------------------------ */
  #ifndef BPM_FILE_T
    #define BPM_FILE_T int
  #endif
  #ifndef BPM_FILE_OPEN
    #define BPM_FILE_OPEN(T, P, M) ((void)0)
  #endif
  #ifndef BPM_FILE_WRITE
    #define BPM_FILE_WRITE(T, V) (0)
  #endif
  #ifndef BPM_FILE_READ
    #define BPM_FILE_READ(T) (-1)
  #endif
  #ifndef BPM_FILE_CLOSE
    #define BPM_FILE_CLOSE(T) ((void)0)
  #endif

  /* Pipes — unimplemented stubs ------------------------------------------ */
  #ifndef BPM_PIPE_T
    #define BPM_PIPE_T int
  #endif
  #ifndef BPM_PIPE_OPEN
    #define BPM_PIPE_OPEN(T, P, M) ((void)0)
  #endif
  #ifndef BPM_PIPE_WRITE
    #define BPM_PIPE_WRITE(T, V) (0)
  #endif
  #ifndef BPM_PIPE_READ
    #define BPM_PIPE_READ(T) (-1)
  #endif
  #ifndef BPM_PIPE_CLOSE
    #define BPM_PIPE_CLOSE(T) ((void)0)
  #endif

  /* System / math -------------------------------------------------------- */
  #ifndef BPM_SYSTEM
    #define BPM_SYSTEM(P) (0)
  #endif
  #ifndef BPM_ROUND
    #define BPM_ROUND nearbyint
  #endif

  /* Timing (real hardware) ----------------------------------------------- */
  #ifndef BPM_DELAY
    #define BPM_DELAY delay
  #endif
  #ifndef BPM_DELAY_MICROSECONDS
    #define BPM_DELAY_MICROSECONDS delayMicroseconds
  #endif
  #ifndef BPM_MICROS
    #define BPM_MICROS micros
  #endif
  #ifndef BPM_MILLIS
    #define BPM_MILLIS millis
  #endif

#endif