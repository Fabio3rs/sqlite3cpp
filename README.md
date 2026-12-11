# sqlite3cpp

Sobrecargas C++20 para a API do SQLite. A biblioteca oferece smart pointers RAII
para conexões, statements e mensagens de erro, além de operações com códigos de
retorno ou exceções. A ligação continua sendo feita com a biblioteca SQLite.

```cpp
#include <sqlite3.hpp>

int main() {
    auto db = sqlite3_open(":memory:");
    auto stmt = sqlite3_prepare_v2(db, "SELECT 42");

    if (sqlite3_step(stmt) != SQLITE_ROW)
        return 1;

    return sqlite3_column_int(stmt, 0) == 42 ? 0 : 1;
}
```

As sobrecargas com parâmetros de saída exigem smart pointers inicialmente vazios.
As versões que retornam o recurso lançam `sqlite3_error` em caso de erro do SQLite.
SQL vazio ou composto somente de comentários pode produzir um statement vazio.
A abertura com `std::string_view` pode alocar para acrescentar um terminador.
A preparação de SQL recebe a view com seu tamanho e dispensa essa cópia.

## Compilação e testes

O header requer C++20, CMake 3.16 ou mais recente para o build e SQLite 3.8.7
ou mais recente com os arquivos de desenvolvimento instalados.

```sh
cmake -S . -B build-header -DCMAKE_CXX_COMPILER=g++-14
cmake --build build-header
(cd build-header && ctest --output-on-failure)
```

Para testar também `import sqlite3;`, use CMake 3.28 ou mais recente, Ninja e
Clang com `clang-scan-deps` disponível.

```sh
cmake -S . -B build-module -G Ninja -DCMAKE_CXX_COMPILER=clang++ \
  -DSQLITE3CPP_BUILD_MODULE=ON
cmake --build build-module
ctest --test-dir build-module --output-on-failure
```

O módulo reutiliza `include/sqlite3.hpp` e exporta um subconjunto da API C,
as sobrecargas C++ e constantes selecionadas. O CMake disponibiliza o alvo
`sqlite3cpp_module` durante o build. A instalação distribui a interface-fonte
em `share/sqlite3cpp/modules/sqlite3.cppm` para compilação pelo consumidor.

## Instalação e empacotamento

```sh
cmake --install build-header --prefix "$PWD/install"
cpack --config build-header/CPackConfig.cmake -B build-header/packages
```

Por padrão, o CPack gera um `.tar.gz` (ou `.zip` no Windows) e um checksum
SHA-256. O pacote contém o header, a interface-fonte do módulo e os metadados
de integração. O consumidor precisa ter SQLite instalado.

### CMake

Adicione o prefixo de instalação a `CMAKE_PREFIX_PATH` ao configurar o
consumidor.

```cmake
find_package(sqlite3cpp CONFIG REQUIRED)
target_link_libraries(meu_programa PRIVATE sqlite3cpp::sqlite3cpp)
```

### pkg-config

Aponte `PKG_CONFIG_PATH` para o diretório que contém `sqlite3cpp.pc`. Com o
layout de instalação padrão em `lib`:

```sh
export PKG_CONFIG_PATH="$PWD/install/lib/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
c++ -std=c++20 $(pkg-config --cflags sqlite3cpp) exemplo.cpp \
  $(pkg-config --libs sqlite3cpp) -o exemplo
```

O caminho da interface-fonte instalada está disponível com
`pkg-config --variable=cxx_module_sqlite3 sqlite3cpp`.

## Diretórios

- `include/` contém o header público.
- `modules/` contém a interface do módulo.
- `tests/` contém o smoke test das duas interfaces.
- `cmake/` contém os modelos dos metadados de instalação.
