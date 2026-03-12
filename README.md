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


## Notas

- O projeto contém um placeholder para aceitação de clientes.
- Voce pode modificar `PORT` ou `BUFFER_SIZE` editando `main.c`.