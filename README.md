# Sistema de Monitoramento de Temperatura e Umidade com ESP32 e DHT11

Este projeto implementa um sistema de monitoramento ambiental em tempo real utilizando um ESP32, sensor DHT11 e uma interface web responsiva. O sistema coleta dados de temperatura e umidade e os exibe em um dashboard web em tempo real.

## Como usar

Configure o nome e a senha da sua internet e, se você quiser, modifique o broker que está usando para qualquer um de sua preferência.  
Faça essas mudanças no arquivo `main.cpp`, depois faça o upload do código no seu ESP32.  
Após isso, acesse o IP do ESP e você poderá baixar ou excluir o arquivo com os valores guardados na memória do dispositivo.

## Interface web

Acesse o arquivo `script.js` e modifique o `ESP_IP` para o IP atual do seu ESP na rede.  
Depois, modifique o `BROKER` e o `TOPIC` para os mesmos que você está utilizando para enviar as informações com o ESP.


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
- Armazenamento local de dados em arquivo CSV (SPIFFS)
- Servidor HTTP integrado para gerenciamento de dados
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
  - SPIFFS para armazenamento local
  - Servidor HTTP integrado
  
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

2. **Sistema de Arquivos**:
   - O sistema SPIFFS será automaticamente inicializado
   - Um arquivo CSV será criado automaticamente para armazenar as leituras
   - Acesse `http://<IP-DO-ESP32>/` para gerenciar os dados

3. **Interface Web**:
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

## Visualização e Armazenamento dos Dados

### Dashboard Web
O dashboard web exibe:
- Valores atuais de temperatura e umidade
- Gráficos de linha mostrando o histórico das últimas 20 leituras
- Status da conexão MQTT
- Timestamp da última atualização

### Armazenamento Local
O ESP32 oferece:
- Armazenamento automático das leituras em arquivo CSV
- Interface web local para gerenciamento de dados
- Download do histórico completo em formato CSV
- Estrutura do arquivo CSV:
  ```csv
  data_hora,temperatura,umidade
  2023-10-19 14:30:00,25.60,65.30
  ```

## Como Executar

1. **ESP32**:
   - Abra o projeto no PlatformIO
   - Configure as credenciais WiFi
   - Faça o upload do código para o ESP32
   - Após inicialização, anote o IP mostrado no Monitor Serial

2. **Gerenciamento de Dados Local**:
   - Acesse `http://<IP-DO-ESP32>/` em um navegador
   - Use a interface para:
     - Visualizar informações do dispositivo
     - Baixar o arquivo CSV com histórico de leituras
     - Limpar o histórico de dados (mantendo estrutura do arquivo)

3. **Interface Web**:
   - Hospede os arquivos da pasta `Monitor_dht11_web` em um servidor web
   - Ou abra diretamente o `index.html` em um navegador

## Contribuição

Sinta-se à vontade para contribuir com melhorias, correções de bugs ou novas funcionalidades através de Pull Requests.