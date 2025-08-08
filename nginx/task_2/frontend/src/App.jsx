import './App.css'
import {BrowserRouter, Route, Routes} from "react-router-dom";
import Home from "./Home.jsx";
import CacheComponent from "./Cache.jsx";

function App() {

    return (
        <BrowserRouter>
            <Routes>
                <Route path="/" element={<Home/>}/>
                <Route path="/cache/:paramId" element={<CacheComponent/>}/>
            </Routes>
        </BrowserRouter>
    )
}

export default App
