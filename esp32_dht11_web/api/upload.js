export default function handler(req, res) {
  if (req.method === "POST") {
    console.log("Received:", req.body);
    return res.status(200).json({ message: "OK" });
  } else {
    res.status(405).json({ message: "Method Not Allowed" });
  }
}
