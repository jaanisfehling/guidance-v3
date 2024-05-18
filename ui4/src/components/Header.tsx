import { Link } from "react-router-dom";

export default function Header() {
    return (
        <header className="sticky top-0 z-40">
            <div className="flex items-center justify-between h-14 px-4 border-b border-gray-400 shadow-xl">
                <Link to="/">
                    <img src="/logo_full_black.svg" height="44" width="190" />
                </Link>
                <div className="flex space-x-10 mr-4">
                    <Link to="/setup">Setup</Link>
                    <a href="http://192.168.36.160" target="_blank">IMU</a>
                </div>
            </div>
        </header>
    )
}