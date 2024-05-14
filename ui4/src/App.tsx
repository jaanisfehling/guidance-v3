import "react-grid-layout/css/styles.css";
import "react-resizable/css/styles.css";
import {Responsive, WidthProvider} from "react-grid-layout";
import {useLayoutEffect, useState} from "react";
import Map from "./components/Map";
import DepthOverDistance from "./components/DepthOverDistance";


const ResponsiveGridLayout = WidthProvider(Responsive);

const lgLayout = [
    { i: "a", x: 0, y: 0, w: 4, h: 3 },
    { i: "b", x: 0, y: 3, w: 4, h: 3 },
    { i: "c", x: 4, y: 0, w: 4, h: 3 },
    { i: "d", x: 4, y: 3, w: 4, h: 3 },
    { i: "e", x: 8, y: 0, w: 4, h: 3 },
    { i: "f", x: 8, y: 3, w: 4, h: 3 }
]
const xsLayout = [
    { i: "a", x: 0, y: 0, w: 1, h: 3 },
    { i: "b", x: 0, y: 3, w: 1, h: 3 },
    { i: "c", x: 0, y: 6, w: 1, h: 3 },
    { i: "d", x: 0, y: 9, w: 1, h: 3 },
    { i: "e", x: 0, y: 12, w: 1, h: 3 },
    { i: "f", x: 0, y: 15, w: 1, h: 3 }
]
const defaultLayouts = {lg: lgLayout, md: lgLayout, sm: lgLayout, xs: xsLayout, xxs: xsLayout}

function getLayouts() {
    const layouts = localStorage.getItem("rgl_layouts");
    if (layouts == null) {
        localStorage.setItem("rgl_layouts", JSON.stringify(defaultLayouts));
        return defaultLayouts;
    }
    try {
        return JSON.parse(layouts);
    } catch {
        localStorage.setItem("rgl_layouts", JSON.stringify(defaultLayouts));
        return defaultLayouts;
    }
}

export default function App() {
    const [height, setHeight] = useState(window.innerHeight);
    const [layouts, setLayouts] = useState(getLayouts());

    useLayoutEffect(() => {
        function updateSize() {setHeight(window.innerHeight)}
        window.addEventListener("resize", updateSize);
        return () => window.removeEventListener("resize", updateSize);
    }, []);

    return (
        <ResponsiveGridLayout className="layout overflow-x-hidden"
                                cols={{ lg: 12, md: 12, sm: 1, xs: 1, xxs: 1 }}
                                rowHeight={(height-126)/6}
                                breakpoints={{ lg: 1200, md: 996, sm: 768, xs: 480, xxs: 0 }}
                                layouts={layouts}
                                isBounded={false}
                                isDraggable={!window.matchMedia("(max-width: 768px)").matches}
                                draggableHandle=".drag-handle"
                                onLayoutChange={(_: any, layouts: any) => {setLayouts(layouts); localStorage.setItem("rgl_layouts", JSON.stringify(layouts));}}>
            <div key="a">
                Component A
            </div>
            <div key="b">
                <DepthOverDistance/>
            </div>
            <div key="c">
                Component C
            </div>
            <div key="d">
                Component D
            </div>
            <div key="e">
                Component E
            </div>
            <div key="f">
                <Map/>
            </div>
        </ResponsiveGridLayout>
    )
}
