const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>Dual Current Monitor</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial, sans-serif; background-color: #121212; color: #e0e0e0; text-align: center; margin: 0; padding: 20px; }
    h1 { margin-bottom: 20px; color: #bb86fc; }
    .container { max-width: 600px; margin: 0 auto; }
    .card { background-color: #1e1e1e; border-radius: 10px; padding: 20px; margin-bottom: 20px; box-shadow: 0 4px 6px rgba(0,0,0,0.3); }
    .gauge-container { display: flex; justify-content: space-around; flex-wrap: wrap; }
    .gauge-box { width: 45%; min-width: 150px; margin: 10px 0; }
    .value { font-size: 2.5rem; font-weight: bold; color: #03dac6; }
    .label { font-size: 1rem; color: #a0a0a0; }
    input[type=text], input[type=number], input[type=password] { width: 100%; padding: 8px; margin: 8px 0; box-sizing: border-box; background: #333; border: 1px solid #555; color: white; border-radius: 4px; }
    button { background-color: #bb86fc; color: black; padding: 10px 20px; border: none; border-radius: 4px; cursor: pointer; font-weight: bold; width: 100%; margin-top: 10px; }
    button:hover { background-color: #9955e8; }
    .status { font-size: 0.8rem; color: #888; margin-top: 5px; }
  </style>
</head>
<body>
  <div class="container">
    <h1>Energy Monitor</h1>
    
    <div class="card">
      <div class="gauge-container">
        <div class="gauge-box">
          <div class="label">Channel 1</div>
          <div id="ch1" class="value">--</div>
          <div class="label">Amps</div>
        </div>
        <div class="gauge-box">
          <div class="label">Channel 2</div>
          <div id="ch2" class="value">--</div>
          <div class="label">Amps</div>
        </div>
      </div>
      <div class="status">Last Update: <span id="time">--</span></div>
    </div>

    <div class="card">
      <h3>WiFi Configuration</h3>
      <form action="/save_wifi" method="POST">
        <label>SSID (Network Name)</label>
        <input type="text" name="ssid" id="wifi_ssid" placeholder="MyWiFi">
        <label>Password</label>
        <input type="password" name="pass" id="wifi_pass" placeholder="Leave empty to keep current">
        <button type="submit">Save & Connect</button>
      </form>
    </div>

    <div class="card">
      <h3>MQTT Configuration</h3>
      <form action="/save_mqtt" method="POST">
        <label>Broker Address</label>
        <input type="text" name="server" id="mqtt_server" placeholder="192.168.1.100">
        <label>Port</label>
        <input type="number" name="port" id="mqtt_port" placeholder="1883" value="1883">
        <label>User (Optional)</label>
        <input type="text" name="user" id="mqtt_user">
        <label>Password (Optional)</label>
        <input type="password" name="pass" id="mqtt_pass">
        <button type="submit">Save & Reboot</button>
      </form>
    </div>
    
    <div class="card">
        <h3>Calibration</h3>
        <form action="/save_cal" method="POST">
            <label>CH1 Multiplier</label>
            <input type="text" name="cal1" id="cal1" placeholder="Current: 30.0">
            <label>CH2 Multiplier</label>
            <input type="text" name="cal2" id="cal2" placeholder="Current: 30.0">
            <button type="submit">Update Calibration</button>
        </form>
    </div>
  </div>

<script>
  function fetchStatus() {
    fetch('/api/status')
      .then(response => response.json())
      .then(data => {
        document.getElementById('ch1').innerText = data.ch1.toFixed(2);
        document.getElementById('ch2').innerText = data.ch2.toFixed(2);
        document.getElementById('time').innerText = new Date().toLocaleTimeString();
      })
      .catch(e => console.error(e));
  }

  function fetchConfig() {
    fetch('/api/config')
      .then(response => response.json())
      .then(data => {
        if(data.wifi_ssid) document.getElementById('wifi_ssid').value = data.wifi_ssid;
        document.getElementById('mqtt_server').value = data.mqtt_server;
        document.getElementById('mqtt_port').value = data.mqtt_port;
        document.getElementById('mqtt_user').value = data.mqtt_user;
        document.getElementById('cal1').value = data.cal1;
        document.getElementById('cal2').value = data.cal2;
      });
  }

  // Poll every 2 seconds
  setInterval(fetchStatus, 2000);
  window.onload = function() {
      fetchStatus();
      fetchConfig();
  };
</script>
</body>
</html>
)rawliteral";
