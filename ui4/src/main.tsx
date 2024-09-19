import React from 'react'
import ReactDOM from 'react-dom/client'
import './index.css'
import StateProvider from './state-provider.tsx'
import { RouterProvider, createBrowserRouter } from 'react-router-dom'
import Home from './routes/Home.tsx'
import Setup from './routes/Setup.tsx'
import Root from './routes/Root.tsx'


const router = createBrowserRouter([{
    path: "/",
    element: <Root />,
    children: [
        {
            path: "/",
            element: <Home />
        },
        {
            path: "/setup",
            element: <Setup />
        }
    ]
}])

ReactDOM.createRoot(document.getElementById('root')!).render(
    <React.StrictMode>
        <StateProvider>
            <RouterProvider router={router} />
        </StateProvider>
    </React.StrictMode>
)
