import React from 'react'
import ReactDOM from 'react-dom/client'
import './index.css'
import StateProvider from './state-provider.tsx'
import Header from './components/Header.tsx'
import { RouterProvider, createBrowserRouter } from 'react-router-dom'
import Home from './routes/Home.tsx'
import Setup from './routes/Setup.tsx'

const router = createBrowserRouter([
    {
        path: "/",
        element: <Home/>
    },
    {
        path: "/setup",
        element: <Setup/>
    }
])

ReactDOM.createRoot(document.getElementById('root')!).render(
    <React.StrictMode>
        <StateProvider>
            <div className="h-screen">
                <Header/>
                <RouterProvider router={router} />
            </div>
        </StateProvider>
    </React.StrictMode>
)
