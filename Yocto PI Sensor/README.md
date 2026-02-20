# Projeto de Automação de Camada Yocto para Raspberry Pi Zero 2W

Este projeto visa facilitar a criação e configuração de camadas customizadas do Yocto Project para dispositivos embarcados baseados em Raspberry Pi Zero 2W, com foco em aplicações de sensores IoT.

## Visão Geral

O objetivo principal é fornecer scripts e receitas Bitbake para automatizar o setup de um ambiente Yocto funcional, incluindo:

1.  **Geração Automática de Camada**: Criação da estrutura de diretórios e metadados (`conf/layer.conf`) para uma nova camada Yocto.
2.  **Receita Bitbake para Aplicação de Sensor**: Definição de como compilar e instalar a aplicação de coleta de dados do sensor no sistema alvo.
3.  **Coleta de Dados e Provisionamento**: Script Python para interagir com sensores e realizar o provisionamento inicial do dispositivo.
4.  **Integração com Systemd**: Configuração de serviços para garantir que a aplicação inicie automaticamente no boot.
5.  **Configuração de Rede (Captive Portal)**: Scripts para configurar o dispositivo como um ponto de acesso (AP) temporário para permitir a conexão inicial e configuração via interface web (captive portal).

## Componentes Principais

-   **Bash Script de Automação**: O coração do projeto, responsável por orquestrar a criação dos arquivos e configurações.
-   **Camada Customizada (`meta-sensor-layer`)**: Contém todas as modificações e adições ao sistema base Yocto.
-   **Aplicação Python**: Lógica de negócio para leitura de sensores.

## Pré-requisitos

-   Ambiente Linux compatível com Yocto (ex: Ubuntu 20.04/22.04 LTS).
-   Ferramentas de build essenciais (`build-essential`, `python3`, `git`, etc.).
-   Espaço em disco suficiente para o build do Yocto.

## Como Usar

Consulte `SETUP.md` para instruções detalhadas de instalação e execução.

## Arquitetura

Para detalhes sobre as decisões de design e fluxo de dados, consulte `ARCHITECTURE.md`.
