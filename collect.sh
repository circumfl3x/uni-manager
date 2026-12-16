#!/bin/bash
OUTPUT="source_code.txt"
>"$OUTPUT"

for file in CMakeLists.txt $(find src -type f \( -name "*.h" -o -name "*.cpp" \) | sort); do
  echo "" >>"$OUTPUT"
  echo "Файл: $file" >>"$OUTPUT"
  echo "" >>"$OUTPUT"
  cat "$file" >>"$OUTPUT"
  echo -e "\n\n" >>"$OUTPUT"
done
echo "Готово! Код собран в $OUTPUT"
