# Configuração e Build do Yocto para Raspberry Pi Zero 2W

Este guia descreve os passos necessários para configurar o ambiente de build e gerar a imagem do sistema para o Raspberry Pi Zero 2W.

## Dependências do Host

Certifique-se de que seu sistema (Ubuntu/Debian recomendado) possui os pacotes necessários:

```bash
sudo apt-get update
sudo apt-get install gawk wget git-core diffstat unzip texinfo gcc-multilib \
     build-essential chrpath socat cpio python3 python3-pip python3-pexpect \
     xz-utils debianutils iputils-ping python3-git python3-jinja2 libegl1-mesa \
     libsdl1.2-dev xterm
```

## Clonando o Poky e Meta-RaspberryPi

1.  Clone o repositório principal do Yocto (Poky):
    ```bash
    git clone git://git.yoctoproject.org/poky -b kirkstone
    ```

2.  Clone a camada de suporte de hardware para Raspberry Pi:
    ```bash
    git clone git://git.yoctoproject.org/meta-raspberrypi -b kirkstone
    ```

3.  (Opcional) Clone outras camadas necessárias (ex: `meta-openembedded`).

## Inicializando o Ambiente

Entre no diretório `poky` e inicialize o ambiente de build:

```bash
cd poky
source oe-init-build-env
```

## Configurando `local.conf`

Edite o arquivo `conf/local.conf` e adicione a seguinte linha para definir a máquina alvo:

```bash
MACHINE ?= "raspberrypi0-2w-64"
```

## Adicionando Camadas

Adicione as camadas necessárias ao `conf/bblayers.conf`:

```bash
bitbake-layers add-layer ../meta-raspberrypi
bitbake-layers add-layer /caminho/para/meta-sensor-layer
```

## Compilando a Imagem

Execute o comando Bitbake para iniciar a compilação. Substitua `core-image-base` pela imagem desejada (ou a imagem definida na sua camada):

```bash
bitbake core-image-base
```

*Nota: O primeiro build pode levar várias horas dependendo da potência da sua máquina.*

## Gravando no Cartão SD

Após o término da compilação, a imagem gerada (arquivo `.wic.bz2`) estará em `tmp/deploy/images/raspberrypi0-2w-64/`.

Use o `dd` ou `bmaptool` para gravar no cartão SD:

```bash
sudo bmaptool copy tmp/deploy/images/raspberrypi0-2w-64/core-image-base-raspberrypi0-2w-64.wic.bz2 /dev/sdX
```
*Atenção: Substitua `/dev/sdX` pelo dispositivo correto do seu cartão SD.*
