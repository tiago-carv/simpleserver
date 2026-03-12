# Simple TCP Server

Este repositório contém um projeto simples de server para fins de estudo. O server a porta **9090**.  Ele demonstra o setup básico de socket, binding, and listening.

## Project Structure

```
main.c      # código  fonte do projeto
make.sh      # arquivo de build
README.md   # este arquivo
```

## Building

Rode  da raiz do projeto:

```sh
./make.sh
```

Isso irá criar o executável `simpleserver`.

## Running

Inicie o server com o comando:

```sh
./simpleserver
```

Se executado com sucesso, irá escrever na tela:

```
listening on port 9090
```

The current implementation does not accept connections (the `while(0)` loop is inactive) and serves only as a starting point for expansion.

## Notas

- O projeto contém um placeholdee para aceitação de clientes, que no memento está desativado.
- Voce pode modificar `PORT` ou `BUFFER_SIZE` editando `main.c`.


