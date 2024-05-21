import Map from "../components/Map";
import DepthOverDistance from "../components/DepthOverDistance";
import HDevOverDistance from "../components/HDevOverDistance";


export default function Home() {
    
    return (
        <div className="grid grid-cols-2 gap-4 p-4">
            <div>
                <DepthOverDistance/>
            </div>
            <div>
                <HDevOverDistance/>
            </div>
            <div className="h-80">
                <Map/>
            </div>
        </div>
    )
}
