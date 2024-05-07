export default function Header() {
    return (
        <header className="sticky top-0 z-40">
            <div className="flex items-center justify-between max-h-14 px-4 border-b-2 border-gray-500">
                <img src="/logo_full_black.svg" height="40" width="190"/>
                <div className="flex space-x-2">
                    <a href="http://192.168.36.160" className="flex items-center p-2.5" target="_blank">IMU</a>
                </div>
            </div>
        </header>
    )
}