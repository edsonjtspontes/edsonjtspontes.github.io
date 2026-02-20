# Arquitetura do Sistema Yocto para Sensores IoT

Este documento descreve a arquitetura técnica e as decisões de design para a automação da camada Yocto.

## Diagrama de Fluxo de Automação

```mermaid
graph TD
    A[Início do Script Bash] --> B{Verificar Dependências}
    B -- OK --> C[Criar Estrutura de Diretórios da Camada]
    B -- Falha --> Z[Erro: Instalar Dependências]
    C --> D[Gerar conf/layer.conf]
    D --> E[Criar Receita Bitbake (.bb)]
    E --> F[Copiar Scripts Python e Systemd]
    F --> G[Configurar Captive Portal]
    G --> H[Finalização: Instruções para Build]
```

## Decisões Arquiteturais

### 1. Uso de Bash Scripts para Automação
Optou-se por Bash devido à sua natividade em ambientes Linux e facilidade de integração com ferramentas de sistema, eliminando a necessidade de dependências complexas para o setup inicial.

### 2. Separação de Responsabilidades via Systemd
A aplicação de sensor roda como um serviço systemd isolado (`sensor-app.service`), garantindo:
-   **Reinício Automático**: Em caso de falha.
-   **Logs Centralizados**: Via `journalctl`.
-   **Dependências de Boot**: Inicia apenas após a rede estar disponível.

### 3. Captive Portal para Provisionamento
Para evitar a necessidade de re-flashing ou conexão serial para configurar Wi-Fi em campo, implementou-se um captive portal. O dispositivo inicia em modo AP (Access Point), permitindo que o usuário se conecte e insira as credenciais da rede local via navegador.

## Componentes do Yocto Layer

A camada customizada segue a estrutura padrão do Yocto:

```
meta-sensor-layer/
├── conf/
│   └── layer.conf          # Definição e prioridade da camada
├── recipes-core/
│   └── images/             # Definições de imagem customizada (opcional)
└── recipes-sensor/
    └── sensor-app/
        ├── sensor-app.bb   # Receita Bitbake
        ├── files/
        │   ├── sensor_main.py
        │   └── sensor-app.service
        └── ...
```

## Segurança

-   O serviço systemd roda com um usuário dedicado (não root) sempre que possível para minimizar riscos.
-   O Captive Portal é desativado automaticamente após a configuração bem-sucedida para evitar acesso não autorizado.
