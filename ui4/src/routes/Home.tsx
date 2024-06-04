import Map from "../components/Map";
import DepthOverDistance from "../components/DepthOverDistance";
import HDevOverDistance from "../components/HDevOverDistance";
import MainView from "../components/MainView";


export default function Home() {
    
    return (
        <>
            <div className="w-full h-[400px] flex items-center justify-center m-4">
                <MainView />
            </div>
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
        </>
    )
}
