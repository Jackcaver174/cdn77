const express = require("express")
const cors = require("cors")

const app = express()
const port = 3000

app.use(cors())

app.get("/cache/:id", (req, res) => {
    console.log(req.headers)
    res.send(req.params.id ** 2)
})

app.listen(port, () => {
    console.log("Server running on port: " + port)
})