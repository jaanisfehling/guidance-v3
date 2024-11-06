import { useContext, useEffect, useState } from "react";
import { Link } from "react-router-dom";
import { StateContext } from "../state-provider";
import NavModeSelection from "../routes/NavModeSelection";


function getTextAndColor(readyState: number | undefined) {
    switch (readyState) {
        case -1:
            return ["Unknown", "bg-gray-500"];
        case 0:
            return ["Connecting...", "bg-yellow-500"];
        case 1:
            return ["Connected", "bg-green-500"];
        case 2:
            return ["Closing", "bg-yellow-500"];
        case 3:
            return ["Closed", "bg-red-500"];
        case 4:
            return ["Mock", "bg-purple-500"]
        default:
            return ["Invalid Status", "bg-red-500"];
    }
}

export default function Header() {
    const state = useContext(StateContext);
    const [readyState, setReadyState] = useState<string>("Not connected");
    const [statusColor, setStatusColor] = useState<string>("bg-red-500");
    const [imuReadyState, setImuReadyState] = useState<string>("Not connected");
    const [imuStatusColor, setImuStatusColor] = useState<string>("bg-red-500");

    useEffect(() => {
        const [text, color] = getTextAndColor(state?.readyState);
        setReadyState(text);
        setStatusColor(color);
    }, [state?.readyState]);


    useEffect(() => {
        const [text, color] = getTextAndColor(state?.imuReadyState);
        setImuReadyState(text);
        setImuStatusColor(color);
    }, [state?.imuReadyState]);

    return (
        <header className="sticky top-0 z-40 bg-white">
            <div className="flex items-center justify-between h-14 px-4 border-b border-gray-400 shadow-xl">
                <Link to="/">
                    <img src="/logo_full_black.svg" height="44" width="190" />
                </Link>
                <div className="flex items-center justify-center space-x-4">
                    <div className={"w-44 p-2 rounded text-center " + statusColor}>
                        <p>Server: {readyState}</p>
                    </div>
                    <div className={"w-44 p-2 rounded text-center " + imuStatusColor}>
                        <p>IMU: {imuReadyState}</p>
                    </div>
                </div>
                <div>
                    <NavModeSelection />
                </div>
                <div className="flex space-x-10 mr-4">
                    <Link to="/setup">Setup</Link>
                    <a href="http://192.168.36.160" target="_blank">IMU</a>
                </div>


            </div>
        </header>
    )
}