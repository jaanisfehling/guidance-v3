import { Link } from "react-router-dom";

export default function Header() {
    return (
        <header className="sticky top-0 z-40">
            <div className="flex items-center justify-between h-14 px-4 border-b border-gray-400 shadow-xl">
                <img src="/logo_full_black.svg" height="44" width="190"/>
                <div className="flex space-x-2">
                    <Link to="/setup">Setup</Link>
                    <a href="http://192.168.36.160" className="flex items-center p-2.5" target="_blank">IMU</a>
                </div>
            </div>
        </header>
    )
}