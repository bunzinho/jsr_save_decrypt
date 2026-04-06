#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>

static int32_t file_size(FILE *f)
{
  fseek(f, 0, SEEK_END);
  int32_t size = ftell(f);
  fseek(f, 0, SEEK_SET);
  return size;
}

static void decrypt_save_data(uint8_t *save_data, uint8_t *key)
{
  int const SAVEDATA_SIZE = 1008;
  for (int idx_file = SAVEDATA_SIZE-1; idx_file >= 0; --idx_file)
  {
    uint8_t key_idx = idx_file % 8;
    uint8_t x = key[key_idx];
    int8_t rot = (x << 5) | (x >> 3);  // ROL8(x, 5)
    key[key_idx] = rot;
    
    int32_t uVar4 = idx_file + rot;
    
    if (uVar4 < 0) {
      uVar4 += SAVEDATA_SIZE;
    } else if (uVar4 > SAVEDATA_SIZE-1) {
      uVar4 -= SAVEDATA_SIZE;
    }
    
    uint8_t a = save_data[idx_file];
    uint8_t b = save_data[uVar4];
    
    save_data[idx_file] = b;
    save_data[uVar4] = (uint8_t)(a ^ b);
  }
}

int wmain(int argc, wchar_t **argv)
{
  if (argc < 2)
  {
    wprintf(L"please enter a file path\n");
    return 1;
  }
  wchar_t *file_name = argv[1];

  FILE *f = _wfopen(file_name, L"rb");
  if (!f)
  {
    wprintf(L"could not open file \"%s\"\n", file_name);
    return 1;
  }

  uint8_t *file_buffer = {0};
  int32_t size = file_size(f);
  if (size >= 2048)
  {
    file_buffer = malloc(size);
    fread_s(file_buffer, size, 1, size, f);
  }
  else
  {
    wprintf(L"file \"%s\" is too small, expecting JETSET___SYS file type of 2048 bytes\n", file_name);
  }
  fclose(f);

  if (file_buffer)
  {
    int const SAVEDATA_OFFSET = 640;
    int const KEYOFFSET = 1648;
    
    uint8_t *save_data = file_buffer+SAVEDATA_OFFSET;
    uint8_t key[8];
    memcpy_s(key, sizeof(key), file_buffer+KEYOFFSET, 8);
    
    decrypt_save_data(save_data, key);
    
    wchar_t *file_out_name = L"JETSET___SYS_decrypted";
    FILE *file_out = _wfopen(file_out_name, L"wb");
    if (file_out)
    {
      size_t n = fwrite(file_buffer, 1, size, file_out);
      fclose(file_out);
      wprintf(L"wrote %zd bytes to output file: %s\n", n, file_out_name);
    }
    else
    {
      wprintf(L"could not open file %s for writing\n", file_out_name);
    }
    free(file_buffer);
  }
}
