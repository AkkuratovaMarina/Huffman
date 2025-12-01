#ifndef BITIO_H
#define BITIO_H

#include <stdio.h>

// === Запись битов ===

/**
 * Записывает один бит в выходной файл
 * Вызывать flush_bits() в конце
 */
void write_bit(FILE* out, unsigned char bit);

/**
 * Дописывает оставшиеся биты (если <8) и сбрасывает буфер
 */
void flush_bits(FILE* out);

// === Чтение битов ===

/**
 * Состояние побитового чтения из файла
 */
typedef struct {
    FILE* file;              // входной файл
    unsigned char buffer;    // текущий прочитанный байт
    int bits_read;           // сколько битов из buffer уже прочитано (0–8)
} BitReader;

/**
 * Создаёт объект для побитового чтения
 */
BitReader* create_bit_reader(FILE* file);

/**
 * Читает следующий бит (0 или 1). Возвращает -1 при EOF
 */
int read_bit(BitReader* br);

/**
 * Освобождает память, занятую BitReader
 */
void destroy_bit_reader(BitReader* br);

#endif