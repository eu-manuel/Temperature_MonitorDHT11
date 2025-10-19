# Sistema de Monitoramento de Temperatura e Umidade com ESP32 e DHT11

Este projeto implementa um sistema de monitoramento ambiental em tempo real utilizando um ESP32, sensor DHT11 e uma interface web responsiva. O sistema coleta dados de temperatura e umidade e os exibe em um dashboard web em tempo real.

## Estrutura do Projeto

```
├── src/
│   └── main.cpp           # Código fonte do ESP32
├── Monitor_dht11_web/     # Interface web
│   ├── index.html        # Estrutura da página
│   ├── style.css         # Estilos da interface
│   └── script.js         # Lógica do frontend
└── platformio.ini        # Configuração do PlatformIO
```

## Funcionalidades

### Microcontrolador (ESP32)
- Leitura de temperatura e umidade usando sensor DHT11
- Conexão WiFi automática
- Sincronização de tempo via NTP
- Publicação de dados via MQTT
- Envio periódico de leituras a cada 10 segundos

### Interface Web
- Dashboard responsivo e moderno
- Exibição em tempo real dos valores de temperatura e umidade
- Gráficos dinâmicos para visualização histórica
- Indicador de status da conexão MQTT
- Compatível com dispositivos móveis

## Tecnologias Utilizadas

- **Hardware**:
  - ESP32
  - Sensor DHT11
  
- **Backend**:
  - PlatformIO
  - Bibliotecas Arduino
  - MQTT para comunicação
  
- **Frontend**:
  - HTML5
  - CSS3
  - JavaScript
  - Chart.js para gráficos
  - MQTT.js para comunicação websocket

## Configuração

1. **ESP32**:
   - Conecte o sensor DHT11 ao pino 4 do ESP32
   - Atualize as credenciais WiFi no arquivo `main.cpp`:
     ```cpp
     const char* ssid = "SUA_REDE_WIFI";
     const char* password = "SUA_SENHA_WIFI";
     ```

2. **Interface Web**:
   - A interface web já está configurada para se conectar ao broker MQTT público HiveMQ
   - Abra o arquivo `index.html` em um navegador moderno

## Protocolo de Comunicação

O sistema utiliza o protocolo MQTT com o seguinte formato de mensagem JSON:

```json
{
  "data_hora": "2023-10-19 14:30:00",
  "temperatura": 25.6,
  "umidade": 65.3
}
```

- Tópico MQTT: `emanuel/esp`
- Broker: `broker.hivemq.com`
- Porta WebSocket: 8884 (WSS)
- Porta MQTT: 1883

## Visualização dos Dados

O dashboard web exibe:
- Valores atuais de temperatura e umidade
- Gráficos de linha mostrando o histórico das últimas 20 leituras
- Status da conexão MQTT
- Timestamp da última atualização

## Como Executar

1. **ESP32**:
   - Abra o projeto no PlatformIO
   - Configure as credenciais WiFi
   - Faça o upload do código para o ESP32

2. **Interface Web**:
   - Hospede os arquivos da pasta `Monitor_dht11_web` em um servidor web
   - Ou abra diretamente o `index.html` em um navegador

## Contribuição

Sinta-se à vontade para contribuir com melhorias, correções de bugs ou novas funcionalidades através de Pull Requests.