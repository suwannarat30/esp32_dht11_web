let sensorData = { temperature: 0, humidity: 0 };

export default function handler(req, res) {
  if (req.method === "GET") {
    res.status(200).json(sensorData);
  }
}
