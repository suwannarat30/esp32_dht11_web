
const express = require("express");
const app = express();
const port = 3000;

let sensorData = { temperature: 0, humidity: 0 };

app.use(express.json());

// รับข้อมูลจาก ESP32
app.post("/upload", (req, res) => {
  sensorData = req.body;
  console.log("Received:", sensorData);
  res.send("OK");
});

// แสดงผลบนเว็บ
app.get("/", (req, res) => {
  res.send(`
    <html>
      <head><title>ESP32 Sensor Data</title></head>
      <body style="font-family: Arial; text-align: center; margin-top: 50px;">
        <h2>🌡️ Temperature & Humidity from ESP32</h2>
        <p>Temperature: ${sensorData.temperature} °C</p>
        <p>Humidity: ${sensorData.humidity} %</p>
      </body>
    </html>
  `);
});

app.listen(port, () => {
  console.log(`Server running at http://localhost:${port}`);
});
