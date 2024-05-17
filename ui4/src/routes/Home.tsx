
import Map from "../components/Map";
import DepthOverDistance from "../components/DepthOverDistance";


export default function Home() {
    
    return (
        <div className="grid grid-cols-2 gap-4 h-full">
            <div>
                <DepthOverDistance/>
            </div>
            <div className="h-80">
                <Map/>
            </div>
        </div>
    )
}
