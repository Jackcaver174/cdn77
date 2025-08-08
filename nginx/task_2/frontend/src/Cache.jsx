import {useParams} from "react-router-dom";
import {useEffect, useState} from "react";

function CacheComponent() {
    const {paramId} = useParams()

    const [id, setId] = useState(null);

    useEffect(() => {
        const fetchData = async () => {
            const response = await fetch(`/api/cache/${paramId}`, {}).then(res => res.json())
            console.log(response)
            setId(response)
        }
        fetchData()

    }, [paramId])

    return (
        <h1>The answer is {id}</h1>
    )
}

export default CacheComponent